/*
 * Dashboard IoT Multissensor — ESP32 + LDR + potenciômetro + OLED SSD1306
 * Autor: Felipe Grolla
 *
 * Lê um LDR e um potenciômetro (ADC1), serve um dashboard web pelo LittleFS
 * (HTML/JS/Chart.js locais, sem CDN) e transmite os valores por WebSocket
 * a cada 200 ms. A OLED espelha os valores e um mini-gráfico dos últimos 60 s.
 *
 *   GPIO34 -> divisor LDR (3V3 - LDR - GPIO34 - 10k - GND)
 *   GPIO35 -> cursor do potenciômetro 10k (pontas em 3V3 e GND)
 *   GPIO21 -> SDA da OLED          GPIO22 -> SCL da OLED
 *   3V3    -> VCC da OLED, topo do LDR e do pot       GND -> GND comum
 *
 * ADC1 (GPIO32–39) porque o ADC2 não funciona com o Wi-Fi ligado.
 * Lógica testável (filtro, histórico, JSON, taxa de envio) fica em .h/.cpp
 * sem Arduino.h, com testes em tests/. Este .ino só cuida de hardware, rede e desenho.
 *
 * Antes de gravar:
 *   1. Copie secrets_example.h para secrets.h e preencha o Wi-Fi.
 *   2. Grave o sketch e depois faça o upload da pasta data/ para o LittleFS
 *      (passo a passo no README: plugin arduino-littlefs-upload no IDE 2.x).
 *   3. Abra http://dashboard.local ou o IP mostrado na OLED.
 */

#include <WiFi.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

#include "secrets.h"
#include "amostragem.h"
#include "historico.h"
#include "frame_json.h"
#include "taxa.h"

#define OLED_LARGURA   128
#define OLED_ALTURA     64
#define OLED_ENDERECO 0x3C

const uint8_t PIN_SDA = 21;
const uint8_t PIN_SCL = 22;
const uint8_t PIN_LDR = 34;  // ADC1_CH6 (só entrada)
const uint8_t PIN_POT = 35;  // ADC1_CH7 (só entrada)

const char* HOSTNAME = "dashboard";  // http://dashboard.local

#define AMOSTRA_MS       20UL     // 50 Hz por canal
#define JANELA_MEDIA     10       // 10 x 20 ms = média dos últimos 200 ms
#define ENVIO_MS        200UL     // broadcast WebSocket (5 frames/s)
#define HISTORICO_MS  60000UL     // gráfico de 60 s
#define OLED_MS         200UL
#define LIMPEZA_WS_MS  1000UL
#define LOG_MS        10000UL
#define WIFI_RETRY_MS 10000UL
#define MAX_CLIENTES      4

// Faixa útil do ADC com atenuação de 11 dB (~0,15 V a ~3,1 V).
#define MV_MIN    0
#define MV_MAX 3100

Adafruit_SSD1306 display(OLED_LARGURA, OLED_ALTURA, &Wire, -1);
AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

MediaMovel mediaLdr(JANELA_MEDIA);
MediaMovel mediaPot(JANELA_MEDIA);
Historico historico(HISTORICO_MS);
ControleTaxa taxaAmostra(AMOSTRA_MS);
ControleTaxa taxaEnvio(ENVIO_MS);
ControleTaxa taxaOled(OLED_MS);
ControleTaxa taxaLimpeza(LIMPEZA_WS_MS);
ControleTaxa taxaLog(LOG_MS);
EstatisticaEnvio estatistica;

Frame atual = {0, 0, 0, 0, 0};
bool oledOk = false;
bool estavaConectado = false;
uint32_t ultimaTentativaWiFi = 0;

// Clientes novos esperando o histórico. O callback do WebSocket roda na task
// do AsyncTCP; o envio do histórico (que lê o buffer) acontece no loop().
portMUX_TYPE muxNovos = portMUX_INITIALIZER_UNLOCKED;
uint32_t novosClientes[MAX_CLIENTES];
uint8_t qtdNovos = 0;

// Buffer estático do histórico: sem malloc a cada conexão.
static char bufHistorico[tamanhoMaximoHistorico(Historico::CAP)];

// Página mostrada quando a pasta data/ ainda não foi enviada ao LittleFS.
const char PAGINA_SEM_LITTLEFS[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="pt-BR"><meta charset="utf-8"><title>Dashboard IoT</title>
<body style="font-family:sans-serif;max-width:40em;margin:2em auto">
<h2>Falta o upload do LittleFS</h2>
<p>O firmware está rodando, mas a pasta <code>data/</code> (index.html, app.js,
style.css, chart.umd.min.js) não está na memória da placa.</p>
<p>No Arduino IDE 2.x: feche o Monitor Serial, aperte <b>Ctrl+Shift+P</b> e rode
<b>Upload LittleFS to Pico/ESP8266/ESP32</b>. Instruções completas no README.</p>
<p>Enquanto isso, os dados ao vivo estão em <code>ws://&lt;ip&gt;/ws</code>.</p>
</body></html>)HTML";

// ---------------------------------------------------------------- Wi-Fi

// Wi-Fi não bloqueante: tenta de novo a cada WIFI_RETRY_MS, nunca trava o loop.
void garantirWiFi() {
  const bool conectado = WiFi.status() == WL_CONNECTED;
  if (conectado != estavaConectado) {
    estavaConectado = conectado;
    if (conectado) {
      Serial.printf("Wi-Fi ok: http://%s  (http://%s.local)\n",
                    WiFi.localIP().toString().c_str(), HOSTNAME);
      MDNS.end();
      if (MDNS.begin(HOSTNAME)) MDNS.addService("http", "tcp", 80);
    } else {
      Serial.println("Wi-Fi caiu, tentando reconectar...");
    }
  }
  if (conectado) return;
  if (ultimaTentativaWiFi != 0 && millis() - ultimaTentativaWiFi < WIFI_RETRY_MS) return;
  ultimaTentativaWiFi = millis();
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_SENHA);
}

// ---------------------------------------------------------------- WebSocket

void aoEventoWs(AsyncWebSocket* servidor, AsyncWebSocketClient* cliente,
                AwsEventType tipo, void* arg, uint8_t* dados, size_t tam) {
  (void)arg;
  (void)dados;
  (void)tam;
  if (tipo == WS_EVT_CONNECT) {
    if (servidor->count() > MAX_CLIENTES) {
      cliente->close();  // limite de clientes: protege RAM e banda
      return;
    }
    // Cliente lento: o loop() descarta frames (availableForWriteAll) em vez
    // de deixar a biblioteca derrubar a conexão quando a fila enche.
    cliente->setCloseClientOnQueueFull(false);
    portENTER_CRITICAL(&muxNovos);
    if (qtdNovos < MAX_CLIENTES) novosClientes[qtdNovos++] = cliente->id();
    portEXIT_CRITICAL(&muxNovos);
    Serial.printf("WS #%lu conectou (%u clientes)\n", (unsigned long)cliente->id(),
                  (unsigned)servidor->count());
  } else if (tipo == WS_EVT_DISCONNECT) {
    Serial.printf("WS #%lu saiu\n", (unsigned long)cliente->id());
  }
  // O dashboard só recebe dados; mensagens vindas do navegador são ignoradas.
}

// Manda o histórico de 60 s para quem acabou de conectar (gráfico já nasce cheio).
void enviarHistoricoPendentes() {
  uint32_t ids[MAX_CLIENTES];
  uint8_t n;
  portENTER_CRITICAL(&muxNovos);
  n = qtdNovos;
  for (uint8_t i = 0; i < n; i++) ids[i] = novosClientes[i];
  qtdNovos = 0;
  portEXIT_CRITICAL(&muxNovos);
  if (n == 0) return;

  const size_t len = serializaHistorico(historico, bufHistorico, sizeof(bufHistorico));
  if (len == 0) return;
  for (uint8_t i = 0; i < n; i++) ws.text(ids[i], bufHistorico, len);
}

// ---------------------------------------------------------------- sensores

void amostrar() {
  const uint32_t mvLdr = analogReadMilliVolts(PIN_LDR);  // calibração de fábrica (eFuse)
  const uint32_t mvPot = analogReadMilliVolts(PIN_POT);
  mediaLdr.adiciona((uint16_t)mvLdr);
  mediaPot.adiciona((uint16_t)mvPot);
}

void publicar(uint32_t agora) {
  atual.t = agora;
  atual.ldrMv = mediaLdr.media();
  atual.potMv = mediaPot.media();
  atual.ldr = mvParaPercentual(atual.ldrMv, MV_MIN, MV_MAX);
  atual.pot = mvParaPercentual(atual.potMv, MV_MIN, MV_MAX);

  Ponto p = {atual.t, atual.ldr, atual.pot};
  historico.adiciona(p);  // histórico enche mesmo sem ninguém conectado

  const uint32_t clientes = ws.count();
  if (clientes == 0) return;
  const bool enviar = deveTransmitir(true, clientes, ws.availableForWriteAll());
  estatistica.registra(enviar);
  if (!enviar) return;  // fila cheia (cliente lento): descarta este frame

  char buf[FRAME_JSON_MAX];
  const size_t len = serializaFrame(atual, buf, sizeof(buf));
  if (len > 0) ws.textAll(buf, len);
}

// ---------------------------------------------------------------- OLED

void desenharGrafico(int16_t y0, int16_t altura) {
  const uint16_t n = historico.tamanho();
  int16_t antL = -1, antP = -1;
  for (uint16_t x = 0; x < OLED_LARGURA; x++) {
    const int32_t i = indiceDecimado(x, OLED_LARGURA, n);
    if (i < 0) continue;
    const int16_t yL = y0 + altura - 1 - (int16_t)(historico.valor((uint16_t)i, CANAL_LDR) * (altura - 1) / 100);
    const int16_t yP = y0 + altura - 1 - (int16_t)(historico.valor((uint16_t)i, CANAL_POT) * (altura - 1) / 100);
    if (antL >= 0) display.drawLine(x - 1, antL, x, yL, SSD1306_WHITE);  // LDR: linha contínua
    if (x % 2 == 0) display.drawPixel(x, yP, SSD1306_WHITE);             // pot: pontilhado
    antL = yL;
    antP = yP;
  }
  (void)antP;
}

void desenhar() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  if (WiFi.status() == WL_CONNECTED) {
    display.print(WiFi.localIP());
  } else {
    display.print("conectando Wi-Fi...");
  }
  display.setCursor(110, 0);
  display.printf("c%u", (unsigned)ws.count());

  display.setCursor(0, 10);
  display.printf("LDR %3u%%   POT %3u%%", (unsigned)atual.ldr, (unsigned)atual.pot);

  display.drawFastHLine(0, 19, OLED_LARGURA, SSD1306_WHITE);
  desenharGrafico(21, OLED_ALTURA - 21);
  display.display();
}

// ---------------------------------------------------------------- setup/loop

void configurarServidor() {
  const bool temSite = LittleFS.exists("/index.html");
  if (!temSite) {
    Serial.println(F("LittleFS sem /index.html: faca o upload da pasta data/."));
    server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
      req->send(200, "text/html; charset=utf-8", PAGINA_SEM_LITTLEFS);
    });
  }
  ws.onEvent(aoEventoWs);
  server.addHandler(&ws);
  // Chart.js não muda: deixa o navegador guardar em cache por 1 dia.
  server.serveStatic("/chart.umd.min.js", LittleFS, "/chart.umd.min.js")
      .setCacheControl("max-age=86400");
  server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
  server.onNotFound([](AsyncWebServerRequest* req) { req->send(404, "text/plain", "404"); });
  server.begin();
}

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);  // faixa ~0–3,1 V nos dois canais

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(400000);
  oledOk = display.begin(SSD1306_SWITCHCAPVCC, OLED_ENDERECO);
  if (!oledOk) {
    // Sem OLED o dashboard web continua funcionando.
    Serial.println(F("OLED nao encontrada (confira fios e endereco 0x3C)."));
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Dashboard IoT");
    display.println("iniciando...");
    display.display();
  }

  if (!LittleFS.begin(true)) Serial.println(F("Falha ao montar o LittleFS."));

  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  configurarServidor();
}

void loop() {
  const uint32_t agora = millis();
  garantirWiFi();

  if (taxaAmostra.pronto(agora)) amostrar();
  if (taxaEnvio.pronto(agora)) publicar(agora);
  enviarHistoricoPendentes();

  if (taxaLimpeza.pronto(agora)) ws.cleanupClients(MAX_CLIENTES);
  if (oledOk && taxaOled.pronto(agora)) desenhar();

  if (taxaLog.pronto(agora)) {
    Serial.printf("heap livre: %lu B | clientes: %u | descarte: %u%%\n",
                  (unsigned long)ESP.getFreeHeap(), (unsigned)ws.count(),
                  (unsigned)estatistica.percentualDescarte());
  }
}
