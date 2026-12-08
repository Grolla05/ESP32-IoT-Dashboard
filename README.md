<div align="center">

# Dashboard IoT Multissensor

**Luz e potenciômetro ao vivo no navegador: ESP32 servindo o próprio dashboard e transmitindo por WebSocket a 5 Hz.**

[![CI](https://github.com/Grolla05/ESP32-IoT-Dashboard/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-IoT-Dashboard/actions/workflows/ci.yml)
![C++](https://img.shields.io/badge/linguagem-C%2B%2B-orange)
![ESP32](https://img.shields.io/badge/placa-ESP32%20DevKit-blue)
![Core](https://img.shields.io/badge/core-esp32%203.1.1-lightgrey)

[**🔌 Esquemático**](Esquemático/iot_dashboard.asc) · [**💾 Firmware**](sketch_iot_dashboard/) · [**🧪 Testes**](tests/)

</div>

---

## 👋 Bem-vindo

O **Dashboard IoT Multissensor** lê um **LDR** e um **potenciômetro** no ESP32 e mostra os dois valores em uma página web servida pela própria placa, com gráfico dos últimos 60 segundos atualizado em tempo real. Nada vem da internet: HTML, CSS, JavaScript e o **Chart.js** ficam gravados na memória flash (LittleFS), e os dados chegam por **WebSocket** a cada 200 ms. A OLED ao lado da placa espelha os mesmos números e desenha um mini-gráfico.

É o projeto do roadmap ESP32 que ensina três blocos de uma vez: servidor HTTP assíncrono, WebSocket e arquivos estáticos no LittleFS.

## 📸 Circuito

| Montagem | Dashboard no navegador |
| :---: | :---: |
| *em breve* | *em breve* |

> As fotos vão para [circuit_images/](circuit_images/) depois da montagem na bancada.

## ✨ Destaques

- Dashboard **100% offline**: Chart.js 4.4.7 servido do LittleFS, sem CDN
- **WebSocket** com frame JSON `{t, ldr, pot, ldrMv, potMv}` a cada 200 ms (5 frames/s)
- Quem abre a página recebe na hora o **histórico de 60 s**, então o gráfico já nasce cheio
- Leitura com `analogReadMilliVolts()` (calibração de fábrica) + **média móvel** de 200 ms
- Até 4 clientes ao mesmo tempo; cliente lento perde frames em vez de travar a placa
- OLED com IP, valores, número de clientes e mini-gráfico (LDR contínuo, pot pontilhado)
- Acesso por `http://dashboard.local` (mDNS) ou pelo IP mostrado na OLED
- Lógica separada do hardware e coberta por **39 testes automatizados** que rodam no PC

## 🧰 Hardware

| Componente | Qtd | Função |
|---|:---:|---|
| ESP32 DevKit (WROOM-32) | 1 | Leitura dos sensores, Wi-Fi, servidor web |
| LDR 5 mm (GL5528 ou similar) | 1 | Sensor de luminosidade |
| Resistor 10 kΩ | 1 | Divisor de tensão com o LDR |
| Potenciômetro linear 10 kΩ | 1 | Entrada analógica manual |
| OLED SSD1306 128×64 I2C | 1 | Espelho local do dashboard |
| Protoboard + jumpers | — | Montagem |

## 🔌 Ligações

| ESP32 | Componente |
|---|---|
| 3V3 | Uma perna do LDR · ponta do pot · VCC da OLED |
| GPIO34 | Outra perna do LDR + resistor 10 kΩ até o GND |
| GPIO35 | Cursor (pino do meio) do potenciômetro |
| GND | Resistor 10 kΩ · outra ponta do pot · GND da OLED |
| GPIO21 | SDA da OLED |
| GPIO22 | SCL da OLED |

> **Por que GPIO34 e GPIO35?** São do **ADC1**. O ADC2 do ESP32 para de funcionar quando o Wi-Fi está ligado. Esses pinos são só de entrada e não têm pull-up, então o divisor do LDR precisa do resistor externo. Use sempre **3V3** nos sensores, nunca 5 V.

O esquemático completo, com os quatro módulos (alimentação, sensores, ESP32 e OLED) e o passo a passo de montagem, está em [`Esquemático/iot_dashboard.asc`](Esquemático/iot_dashboard.asc). Ele abre e simula no **LTspice** (`.op` com `.step` do LDR de 1 kΩ a 1 MΩ; o parâmetro `ALFA` é a posição do pot).

## 🚀 Começar

**1. Arduino IDE 2.x**
- Instale o core **esp32 by Espressif** (3.x) e escolha a placa **ESP32 Dev Module**.
- Em *Ferramentas → Partition Scheme* deixe **Default 4MB with spiffs** (o LittleFS usa essa partição).
- No Library Manager instale as versões do [`sketch.yaml`](sketch_iot_dashboard/sketch.yaml): **ESP Async WebServer** e **Async TCP** (ambas da ESP32Async, compatíveis com o core 3.x), **Adafruit SSD1306** e **Adafruit GFX Library**.

> ⚠️ Instale a *ESP Async WebServer* da **ESP32Async**. Forks antigos (me-no-dev) não compilam no core 3.x.

**2. Credenciais**
Copie `sketch_iot_dashboard/secrets_example.h` para `secrets.h` e preencha a rede Wi-Fi 2,4 GHz. O `secrets.h` fica fora do Git.

**3. Gravar o firmware**
Abra `sketch_iot_dashboard/sketch_iot_dashboard.ino` e clique em *Upload*.

**4. Enviar a pasta `data/` para o LittleFS**
O IDE 2.x não tem esse menu de fábrica; ele vem de um plugin:
1. Baixe o `.vsix` mais recente de [earlephilhower/arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload/releases).
2. Copie o arquivo para `C:\Users\<seu usuário>\.arduinoIDE\plugins\` (crie a pasta `plugins` se não existir; no Linux/macOS é `~/.arduinoIDE/plugins/`).
3. Reinicie o IDE.
4. **Feche o Monitor Serial** (ele ocupa a porta), aperte `Ctrl+Shift+P` e rode **Upload LittleFS to Pico/ESP8266/ESP32**.

O plugin empacota tudo que está em `sketch_iot_dashboard/data/` (`index.html`, `style.css`, `app.js`, `chart.umd.min.js`). Se você esquecer esse passo, a placa mostra uma página explicando o que falta.

<details>
<summary>Sem IDE (arduino-cli + mklittlefs + esptool)</summary>

Com a tabela de partições padrão de 4 MB do core 3.x (dados em `0x290000`, 1,375 MB):

```bash
mklittlefs -c sketch_iot_dashboard/data -s 0x160000 -p 256 -b 4096 littlefs.bin
esptool.py --chip esp32 --port COM5 write_flash 0x290000 littlefs.bin
```
</details>

**5. Abrir o dashboard**
A OLED mostra o IP assim que o Wi-Fi conecta. Abra `http://<ip>` ou `http://dashboard.local` em qualquer navegador da mesma rede.

## ⚙️ Como funciona

```
LDR/pot ──ADC1──► amostra a 50 Hz ──► média móvel (10 amostras)
                                          │ a cada 200 ms
                                          ▼
                            Frame {t, ldr, pot, ldrMv, potMv}
                     ┌────────────┬──────────┴───────────┐
                     ▼            ▼                      ▼
              histórico 60 s   WebSocket /ws          OLED
              (buffer circular)  textAll (se a fila   (valores +
                     │           de todos tem espaço)  mini-gráfico)
                     └──► {"hist":[...]} para quem acaba de conectar
```

- **Ao vivo:** `{"t":12345,"ldr":57,"pot":12,"ldrMv":1881,"potMv":396}`. `t` é o `millis()` da placa; o navegador usa só a diferença entre frames, então não precisa de relógio sincronizado.
- **Histórico:** `{"hist":[[t,ldr,pot],...]}`, até 301 pontos, enviado uma vez por conexão.
- O callback do WebSocket roda na task do AsyncTCP, por isso ele só anota o cliente novo; quem lê o histórico e envia é o `loop()`. Nada é transmitido de dentro de interrupção.
- `ws.cleanupClients(4)` a cada segundo limita os clientes e libera conexões mortas. O heap livre aparece no Serial a cada 10 s, para checar vazamento.

| Arquivo | Papel |
|---|---|
| `sketch_iot_dashboard.ino` | Hardware, Wi-Fi, servidor, WebSocket e OLED (só "cola") |
| `amostragem.h/.cpp` | mV → %, média móvel |
| `historico.h/.cpp` | Janela de 60 s em buffer circular, resumo mín/máx/média, decimação para a OLED |
| `frame_json.h/.cpp` | Serialização dos frames ao vivo e do histórico (snprintf, sem alocação) |
| `taxa.h/.cpp` | Cadência de 200 ms sem deriva, descarte quando a fila enche |
| `data/` | Front-end servido pelo LittleFS |

## 🧪 Testes

A lógica não depende do Arduino e roda no PC, sem placa (framework **Unity**, vendorizado em `tests/vendor/`):

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

São **39 testes** em 4 suítes: filtro e conversão (saturação, arredondamento, janela deslizante), histórico (janela de 60 s, capacidade, virada do `millis()`), JSON (formato exato, pior caso, buffer pequeno) e taxa de envio (5 frames/s, jitter, atraso sem rajada, virada do `millis()`).

O **CI** (GitHub Actions) roda a suíte e compila o firmware para ESP32 com o core e as bibliotecas fixados no `sketch.yaml` em todo push e pull request.

## 📌 Status

- [x] Firmware, front-end, testes automatizados, esquemático e documentação
- [ ] Montagem do circuito com base no esquemático LTspice
- [ ] Teste manual na placa (upload do LittleFS, dashboard ao vivo, reconexão do Wi-Fi, heap estável por 1 h)

## 👤 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Parte do roadmap de projetos ESP32 · Chart.js © Chart.js Contributors (licença MIT)

</div>
