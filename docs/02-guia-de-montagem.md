# 02 — Guia de montagem

Este guia segue o esquemático [`Esquemático/iot_dashboard.asc`](../Esquemático/iot_dashboard.asc) (print em [prints/esquematico.png](prints/esquematico.png)).

## Peças

**Tabela 1 — Lista de peças**

| Componente | Qtd | Função |
| --- | :---: | --- |
| ESP32 DevKit (WROOM-32) | 1 | Leitura dos sensores, Wi-Fi, servidor web |
| LDR 5 mm (GL5528 ou similar) | 1 | Sensor de luminosidade |
| Resistor 10 kΩ | 1 | Divisor de tensão com o LDR (R1) |
| Potenciômetro linear 10 kΩ | 1 | Entrada analógica manual |
| OLED SSD1306 128×64 I2C | 1 | Espelho local do dashboard |
| Protoboard + jumpers | — | Montagem |
| Cabo USB | 1 | Alimentação e gravação |

## Passo a passo

1. **Desligue o USB** antes de mexer na protoboard.
2. Encaixe o ESP32 no meio da protoboard, um lado do pente em cada metade.
3. Puxe o **3V3** e o **GND** do ESP32 para as trilhas laterais (+ e −) da protoboard.
4. **OLED:** VCC na trilha 3V3, GND na trilha GND, SDA no **GPIO21**, SCL no **GPIO22**.
5. **LDR:** uma perna na trilha 3V3, a outra numa coluna livre. Ligue essa coluna ao **GPIO34**.
6. **R1 10 kΩ:** da mesma coluna do LDR (a do GPIO34) até a trilha GND.
7. **Potenciômetro:** pino de uma ponta na trilha 3V3, pino da outra ponta na trilha GND e o **pino do meio (cursor) no GPIO35**.
8. Confira o checklist abaixo e só então ligue o USB.

**Tabela 2 — Ligações**

| ESP32 | Componente |
| --- | --- |
| 3V3 | Uma perna do LDR · uma ponta do pot · VCC da OLED |
| GPIO34 | Outra perna do LDR + R1 10 kΩ até o GND |
| GPIO35 | Cursor (pino do meio) do potenciômetro |
| GPIO21 | SDA da OLED |
| GPIO22 | SCL da OLED |
| GND | R1 · outra ponta do pot · GND da OLED |

## Checklist antes de ligar

- [ ] Nada ligado no **5V/VIN** além do próprio USB.
- [ ] LDR e pot ligados no **3V3**, nunca no 5 V (o ADC aceita no máximo ~3,3 V).
- [ ] Sensores no **GPIO34/35** (ADC1). O ADC2 não funciona com Wi-Fi.
- [ ] SDA e SCL da OLED não estão trocados.
- [ ] Sem curto entre as trilhas 3V3 e GND (teste de continuidade com o multímetro).
