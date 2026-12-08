<div align="center">

<img src="docs/prints/esquematico.png" alt="Esquemático do Dashboard IoT Multissensor" width="720">

# Dashboard IoT Multissensor

**Luz e potenciômetro ao vivo no navegador: o ESP32 serve o próprio dashboard e transmite as leituras por WebSocket a 5 Hz.**

[![CI](https://github.com/Grolla05/ESP32-IoT-Dashboard/actions/workflows/ci.yml/badge.svg)](https://github.com/Grolla05/ESP32-IoT-Dashboard/actions/workflows/ci.yml)
![ESP32](https://img.shields.io/badge/placa-ESP32-red)
![Arduino](https://img.shields.io/badge/framework-Arduino%20(C%2B%2B)-teal)
![LTspice](https://img.shields.io/badge/esquem%C3%A1tico-LTspice-blue)
[![Licença MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-green)](LICENSE)

[**🔌 Esquemático**](Esquemático/iot_dashboard.asc) · [**📖 Documentação**](docs/README.md) · [**🛠️ Guia de montagem**](docs/02-guia-de-montagem.md)

</div>

---

## 👋 Bem-vindo

O **Dashboard IoT Multissensor** lê um **LDR** e um **potenciômetro** no ESP32 e mostra os dois valores numa página web servida pela própria placa, com gráfico dos últimos 60 segundos. Nada vem da internet: a página e o Chart.js ficam na flash (**LittleFS**) e os dados chegam por **WebSocket** a cada 200 ms, enquanto a OLED espelha tudo ao lado da placa. É o projeto do roadmap **ESP32 Projects** que ensina servidor HTTP assíncrono, WebSocket e arquivos estáticos.

## 📸 Telas

| Esquemático (LTspice) | Dashboard no navegador |
| :---: | :---: |
| ![Esquemático](docs/prints/esquematico.png) | ![Dashboard web com gráfico de 60 s](docs/prints/dashboard.png) |
| **Tela da OLED** | |
| ![OLED com IP, valores e mini-gráfico](docs/prints/oled.png) | |

> Todos os prints estão em [docs/prints/](docs/prints/). O dashboard e a OLED são ilustrativos, gerados com dados simulados. Fotos da montagem real ficam em [circuit_images/](circuit_images/) (pendente).

## ✨ Destaques

- Dashboard **100% offline**: `index.html`, `app.js` e Chart.js 4.4.7 servidos do `LittleFS`, sem CDN
- **WebSocket** com frame JSON `{t, ldr, pot, ldrMv, potMv}` a cada 200 ms
- Quem abre a página recebe na hora o **histórico de 60 s**, então o gráfico já nasce cheio
- Leitura calibrada com `analogReadMilliVolts()` no **ADC1** e média móvel de 200 ms
- Até 4 clientes; cliente lento perde frames em vez de travar a placa
- Lógica separada do hardware, coberta por **39 testes** que rodam no PC e no CI

## 🚀 Começar

**Montar:** um LDR, um resistor de 10 kΩ, um potenciômetro de 10 kΩ e uma OLED na protoboard, seguindo o [guia de montagem](docs/02-guia-de-montagem.md).

**Gravar:** copie `sketch_iot_dashboard/secrets_example.h` para `secrets.h`, abra `sketch_iot_dashboard/sketch_iot_dashboard.ino` no Arduino IDE (placa *ESP32 Dev Module*, core 3.x) e envie. Depois envie a pasta `data/` para o LittleFS. Bibliotecas, versões e o plugin do LittleFS estão em [docs/05-build-e-ambiente.md](docs/05-build-e-ambiente.md).

**Testar no PC:** `make -C tests` (Linux/CI) ou `mingw32-make -C tests` (Windows/MSYS2).

## 📚 Documentação

Toda a parte técnica está em [**docs/**](docs/README.md): [visão geral](docs/01-visao-geral.md), [guia de montagem](docs/02-guia-de-montagem.md), [hardware e esquemático](docs/03-hardware-e-esquematico.md), [arquitetura do firmware](docs/04-arquitetura.md), [build e ambiente](docs/05-build-e-ambiente.md), [testes](docs/06-testes.md), [solução de problemas](docs/07-solucao-de-problemas.md) e [como contribuir](docs/09-contribuindo.md).

## 👥 Autor

| [<img src="https://github.com/Grolla05.png" width="80"><br>**Felipe Grolla Freitas**](https://github.com/Grolla05) |
| :---: |

<div align="center">

Parte do portfólio **ESP32 Projects** · [Licença MIT](LICENSE)

</div>
