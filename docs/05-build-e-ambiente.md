# 05 — Build e ambiente

## Arduino IDE 2.x

1. Instale o core **esp32 by Espressif Systems** (3.x; o CI usa a **3.1.1**).
2. Placa: **ESP32 Dev Module**.
3. *Ferramentas → Partition Scheme*: **Default 4MB with spiffs** (1,2 MB de app + 1,375 MB de dados). O LittleFS usa a partição de dados. O firmware ocupa ~86 % da área de app.

## Bibliotecas

As versões abaixo são as fixadas no [`sketch.yaml`](../sketch_iot_dashboard/sketch.yaml), usadas pelo CI.

**Tabela 1 — Bibliotecas**

| Biblioteca (Library Manager) | Versão | Autor |
| --- | --- | --- |
| ESP Async WebServer | 3.7.2 | ESP32Async |
| Async TCP | 3.3.6 | ESP32Async |
| Adafruit SSD1306 | 2.5.13 | Adafruit |
| Adafruit GFX Library | 1.11.11 | Adafruit |
| Adafruit BusIO | 1.16.2 | Adafruit |

> ⚠️ Use a *ESP Async WebServer* e a *Async TCP* da **ESP32Async**. Os forks antigos (me-no-dev) não compilam no core 3.x.

`WiFi`, `ESPmDNS`, `LittleFS` e `Wire` já vêm com o core.

## Credenciais

```bash
cp sketch_iot_dashboard/secrets_example.h sketch_iot_dashboard/secrets.h
```

Preencha `WIFI_SSID` e `WIFI_SENHA` (rede **2,4 GHz**). O `secrets.h` está no `.gitignore` e nunca vai para o repositório.

## Gravar

1. Abra `sketch_iot_dashboard/sketch_iot_dashboard.ino` e clique em *Upload*.
2. Envie a pasta `data/` para o LittleFS (abaixo).
3. Abra o Monitor Serial a 115200: aparece `Wi-Fi ok: http://<ip>`.

## Upload do LittleFS no IDE 2.x

O IDE 2.x não tem esse menu de fábrica; ele vem de um plugin:

1. Baixe o `.vsix` mais recente de [earlephilhower/arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload/releases).
2. Copie para `C:\Users\<seu usuário>\.arduinoIDE\plugins\` (crie a pasta `plugins` se não existir; no Linux/macOS, `~/.arduinoIDE/plugins/`).
3. Reinicie o IDE.
4. **Feche o Monitor Serial** (ele ocupa a porta).
5. `Ctrl+Shift+P` → **Upload LittleFS to Pico/ESP8266/ESP32**.

O plugin empacota tudo que está em `sketch_iot_dashboard/data/`. Se você esquecer esse passo, a placa mostra uma página explicando o que falta.

### Sem IDE (arduino-cli + mklittlefs + esptool)

Com a tabela de partições padrão de 4 MB do core 3.x (dados em `0x290000`, tamanho `0x160000`):

```bash
mklittlefs -c sketch_iot_dashboard/data -s 0x160000 -p 256 -b 4096 littlefs.bin
esptool.py --chip esp32 --port COM5 write_flash 0x290000 littlefs.bin
```

## Compilar pela linha de comando

O mesmo comando do CI, que instala o core e as bibliotecas do `sketch.yaml`:

```bash
arduino-cli compile --profile ci sketch_iot_dashboard
```

## Atualizar o Chart.js

`data/chart.umd.min.js` é o `dist/chart.umd.js` do pacote npm `chart.js` (4.4.7, licença MIT). Para trocar de versão, substitua o arquivo e envie o LittleFS de novo.
