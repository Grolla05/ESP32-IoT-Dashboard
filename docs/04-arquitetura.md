# 04 — Arquitetura do firmware

## Divisão do código

A regra do projeto: **toda decisão fica em `.h/.cpp` de C++ puro**, sem `#include <Arduino.h>`, com o tempo entrando como parâmetro (`uint32_t agora`). O `.ino` só lê pinos, fala com a rede e desenha. Assim a lógica roda e é testada no PC (veja [06 — Testes](06-testes.md)).

**Tabela 1 — Arquivos do sketch**

| Arquivo | Tipo | Papel |
| --- | --- | --- |
| [sketch_iot_dashboard.ino](../sketch_iot_dashboard/sketch_iot_dashboard.ino) | Hardware | Wi-Fi, mDNS, servidor HTTP, WebSocket, ADC e OLED (só "cola") |
| [amostragem.h/.cpp](../sketch_iot_dashboard/amostragem.cpp) | Puro | `mvParaPercentual()` e `MediaMovel` (janela de até 32 amostras) |
| [historico.h/.cpp](../sketch_iot_dashboard/historico.cpp) | Puro | `Historico`: janela de 60 s em buffer circular (CAP 320), `resumo()` mín/máx/média, `indiceDecimado()` para a OLED |
| [frame_json.h/.cpp](../sketch_iot_dashboard/frame_json.cpp) | Puro | `serializaFrame()` e `serializaHistorico()` com `snprintf`, sem alocação |
| [taxa.h/.cpp](../sketch_iot_dashboard/taxa.cpp) | Puro | `ControleTaxa` (cadência sem deriva), `EstatisticaEnvio`, `deveTransmitir()` |
| [data/](../sketch_iot_dashboard/data/) | Front-end | `index.html`, `style.css`, `app.js`, `chart.umd.min.js` servidos pelo LittleFS |

## Agendador do `loop()`

Não há `delay()`. Cada tarefa tem um `ControleTaxa` próprio, e o `loop()` só pergunta "chegou a hora?":

**Tabela 2 — Tarefas periódicas**

| Tarefa | Período | O que faz |
| --- | --- | --- |
| Amostrar | 20 ms | `analogReadMilliVolts` nos dois canais → média móvel |
| Publicar | 200 ms | Monta o `Frame`, grava no histórico, `ws.textAll` se houver cliente e fila livre |
| Histórico pendente | todo loop | Envia `{"hist":[...]}` para clientes recém-conectados |
| Limpeza WS | 1 s | `ws.cleanupClients(4)` |
| OLED | 200 ms | Redesenha a tela |
| Log | 10 s | Heap livre, clientes e % de descarte no Serial |
| Wi-Fi | 10 s | Tenta reconectar se caiu (não bloqueia) |

`ControleTaxa` mantém a cadência fixa: se o loop atrasar um pouco, o próximo envio compensa; se atrasar mais de um período inteiro, ele **ressincroniza** em vez de disparar uma rajada de envios atrasados. As contas usam diferença com sinal, então funcionam na virada do `millis()` (~49 dias).

## Protocolo WebSocket

Endpoint: `ws://<ip>/ws`. A placa só envia; mensagens do navegador são ignoradas.

**Tabela 3 — Mensagens**

| Mensagem | Quando | Formato |
| --- | --- | --- |
| Frame ao vivo | a cada 200 ms | `{"t":12345,"ldr":57,"pot":12,"ldrMv":1881,"potMv":396}` |
| Histórico | uma vez, ao conectar | `{"hist":[[t,ldr,pot],[t,ldr,pot],...]}` (até 320 pontos) |

`t` é o `millis()` da placa. O navegador só usa a diferença entre frames, então não precisa de relógio sincronizado. Se `t` voltar (placa reiniciou), o gráfico recomeça do zero.

## Concorrência

O callback do WebSocket (`aoEventoWs`) roda na **task do AsyncTCP**, não no `loop()`. Por isso ele só anota o `id` do cliente novo numa fila protegida por `portENTER_CRITICAL`; quem lê o histórico e envia é o `loop()`. Nada é enviado de dentro de interrupção.

Proteções contra cliente lento ou em excesso:

- Mais de 4 clientes: a conexão nova é fechada.
- `setCloseClientOnQueueFull(false)`: a biblioteca não derruba o cliente quando a fila enche.
- Antes de cada `textAll`, `ws.availableForWriteAll()` decide; se alguém está com a fila cheia, o frame é **descartado** e contado em `EstatisticaEnvio`.

## Front-end

O `app.js` usa Chart.js com eixo X linear em segundos (`t/1000`) e ajusta `min`/`max` para mostrar sempre os últimos 60 s, com rótulos relativos (`-30 s`). `chart.update('none')` evita animação a 5 Hz. Se a conexão cair, reconecta com espera crescente (1 s, 2 s, 4 s... até 10 s).

## OLED

**Figura 1 — Tela da OLED (ilustrativa)**

![OLED](prints/oled.png)

Linha 1: IP e número de clientes (`c2`). Linha 2: valores atuais. Abaixo, mini-gráfico dos 60 s: LDR em linha contínua e pot pontilhado. `indiceDecimado()` escolhe qual ponto do histórico vai em cada uma das 128 colunas. O PNG é gerado por [tools/oled_preview.py](../tools/oled_preview.py), que reproduz o layout com dados simulados.
