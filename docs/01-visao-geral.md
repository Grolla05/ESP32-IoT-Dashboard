# 01 — Visão geral

## Objetivo

Mostrar, num navegador qualquer da rede local, duas grandezas analógicas lidas pelo ESP32 (luminosidade e a posição de um potenciômetro) **em tempo real**, sem servidor externo, sem nuvem e sem internet. A mesma informação aparece numa tela OLED ao lado da placa.

O projeto existe para ensinar três blocos que voltam em vários projetos seguintes do roadmap:

1. **Servidor HTTP assíncrono** no ESP32 (`ESPAsyncWebServer`), que atende vários navegadores sem travar o `loop()`.
2. **WebSocket**: uma conexão que fica aberta e deixa a placa *empurrar* dados para o navegador, em vez de o navegador perguntar de tempos em tempos (polling).
3. **Arquivos estáticos no LittleFS**: a página, o CSS, o JavaScript e o Chart.js moram na flash da placa.

## Como funciona

A Figura 1 mostra o caminho de uma leitura, do sensor até o gráfico.

**Figura 1 — Fluxo dos dados**

```mermaid
flowchart LR
    LDR[LDR + 10k<br>GPIO34] --> ADC
    POT[Pot 10k<br>GPIO35] --> ADC
    ADC[analogReadMilliVolts<br>50 Hz] --> MM[Média móvel<br>10 amostras]
    MM -->|a cada 200 ms| FR[Frame JSON]
    FR --> HIST[Histórico 60 s<br>buffer circular]
    FR --> WS[WebSocket /ws<br>textAll]
    FR --> OLED[OLED SSD1306]
    HIST -->|ao conectar| WS
    WS --> NAV[Navegador<br>Chart.js]
    FS[(LittleFS<br>index.html, app.js,<br>chart.umd.min.js)] -->|HTTP| NAV
```

1. O navegador abre `http://dashboard.local` (ou o IP da OLED) e baixa a página do LittleFS.
2. O `app.js` abre um WebSocket em `/ws`.
3. A placa responde na hora com o **histórico** dos últimos 60 s e, depois, manda um **frame** a cada 200 ms.
4. O gráfico desliza mostrando sempre os últimos 60 s; os cartões mostram o valor atual, a tensão em mV e o mínimo e o máximo da janela.

## O que o projeto faz

| Recurso | Detalhe |
| --- | --- |
| Leitura | LDR e pot no ADC1, 50 amostras/s por canal, média de 200 ms |
| Conversão | Tensão (0–3100 mV) → 0–100 % |
| Transmissão | JSON por WebSocket a 5 frames/s |
| Histórico | 60 s em memória (até 320 pontos), enviado a cada cliente novo |
| Clientes | Até 4 navegadores ao mesmo tempo |
| OLED | IP, número de clientes, valores e mini-gráfico |
| Rede | Wi-Fi com reconexão automática, mDNS `dashboard.local` |
