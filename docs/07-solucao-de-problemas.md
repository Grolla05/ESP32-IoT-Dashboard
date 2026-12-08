# 07 — Solução de problemas

**Tabela 1 — Sintoma → causa → solução**

| Sintoma | Causa provável | Solução |
| --- | --- | --- |
| Página "Falta o upload do LittleFS" | A pasta `data/` não foi enviada | Faça o upload do LittleFS ([05](05-build-e-ambiente.md#upload-do-littlefs-no-ide-2x)) |
| Menu "Upload LittleFS" não aparece | Plugin fora da pasta certa ou IDE não reiniciado | Confira `~/.arduinoIDE/plugins/` e reinicie o IDE |
| Upload do LittleFS falha com porta ocupada | Monitor Serial aberto | Feche o Monitor Serial e tente de novo |
| Erro de compilação em `AsyncTCP`/`ESPAsyncWebServer` | Fork antigo (me-no-dev) instalado | Remova-o e instale as versões da ESP32Async ([05](05-build-e-ambiente.md#bibliotecas)) |
| "Sketch too big" | Partition Scheme diferente do padrão | Use *Default 4MB with spiffs* |
| OLED fica em "conectando Wi-Fi..." | SSID/senha errados ou rede 5 GHz | Corrija o `secrets.h`; o ESP32 só usa 2,4 GHz |
| `dashboard.local` não abre | mDNS bloqueado (comum em Android/redes corporativas) | Use o IP mostrado na OLED |
| LDR sempre 0 % ou 100 % | R1 ausente ou ligado errado; LDR no 5 V | Refaça o divisor: 3V3 – LDR – GPIO34 – 10k – GND |
| Leitura não muda com Wi-Fi ligado | Sensor num pino do ADC2 | Use GPIO34/35 (ADC1) |
| Valores pulando muito | Fio solto ou protoboard ruim | Encurte os fios; a média móvel já filtra o ruído normal do ADC |
| Pot só chega a ~95 % | O ADC satura perto de 3,1 V | Normal: a escala vai até 3100 mV |
| Status "reconectando…" no navegador | Placa reiniciou ou saiu do Wi-Fi | O `app.js` reconecta sozinho; veja o Serial |
| 5º navegador não conecta | Limite de 4 clientes | Feche uma aba; o limite protege a RAM |
| "OLED nao encontrada" no Serial | Fios SDA/SCL trocados ou endereço diferente | Confira GPIO21/22; o dashboard web continua funcionando |
| Heap livre caindo no Serial | Vazamento | Abra uma issue com o log; o esperado é estável após 1 h |
