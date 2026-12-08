# 03 — Hardware e esquemático

O esquemático [`Esquemático/iot_dashboard.asc`](../Esquemático/iot_dashboard.asc) é dividido em quatro blocos, da esquerda para a direita (Figura 1).

**Figura 1 — Esquemático**

![Esquemático](prints/esquematico.png)

Rótulos com o mesmo nome (`LDR`, `POT`, `SDA`, `SCL`, `V33`, `+5V`) são o mesmo fio. O triângulo é o GND comum.

## Módulo 1 — Fonte

`V1` (5 V) representa o USB e **só existe na simulação**. Na bancada, o USB entra no VIN do ESP32 e o regulador da placa gera os 3V3 que alimentam sensores e OLED.

## Módulo 2 — Sensores

### LDR

O LDR é um resistor que muda com a luz: cerca de **1 kΩ** sob luz forte, **10 kΩ** em ambiente interno e **1 MΩ** no escuro. Com R1 de 10 kΩ para o GND, forma um divisor:

```
V(LDR) = 3,3 V × R1 / (R_LDR + R1)
```

**Tabela 1 — Tensão no GPIO34**

| Situação | R_LDR | V(LDR) | Dashboard |
| --- | --- | --- | --- |
| Luz forte | 1 kΩ | 3,00 V | ~97 % |
| Ambiente | 10 kΩ | 1,65 V | ~53 % |
| Penumbra | 100 kΩ | 0,30 V | ~10 % |
| Escuro | 1 MΩ | 0,03 V | ~1 % |

Mais luz dá mais tensão. R1 = 10 kΩ deixa a faixa "ambiente" no meio da escala do ADC. Se o seu ambiente for muito claro ou muito escuro, troque R1 (4,7 kΩ para ambientes claros, 47 kΩ para escuros).

### Potenciômetro

As duas metades da pista são `RP_A` e `RP_B` no esquemático; o cursor é o nó `POT`. O parâmetro `ALFA` (0 a 1) é a posição do cursor: `V(POT) = 3,3 V × ALFA`. O `+1` nos valores evita resistor de 0 Ω na simulação.

## Módulo 3 — ESP32

Só os pinos usados aparecem no símbolo: `GPIO34`/`GPIO35` (entradas analógicas), `SDA`/`SCL` (I2C), `VIN`, `3V3` e `GND`.

- **ADC1 obrigatório:** o ADC2 do ESP32 é usado pelo rádio. Com o Wi-Fi ligado, `analogRead` em GPIO do ADC2 falha. GPIO32–39 são ADC1.
- GPIO34–39 são **só entrada** e **não têm pull-up interno**, por isso o divisor do LDR precisa de R1 externo.
- Atenuação de 11 dB: faixa útil de ~0,15 V a ~3,1 V. `analogReadMilliVolts()` usa a calibração gravada de fábrica (eFuse), que corrige boa parte da não linearidade do ADC.

## Módulo 4 — OLED

SSD1306 128×64 no barramento I2C, endereço `0x3C`, alimentada em 3V3. Os módulos comuns já trazem resistores de pull-up em SDA/SCL.

## Simular no LTspice

1. Abra `Esquemático/iot_dashboard.asc` no LTspice (os arquivos `.asy` e `modelos_simulacao.lib` precisam estar na mesma pasta).
2. Clique em *Run*. A simulação é um ponto de operação (`.op`) repetido para quatro valores do LDR (`.step param RLDR list 1k 10k 100k 1Meg`).
3. Clique no fio `LDR` para ver `V(ldr)` em cada passo e compare com a Tabela 1.
4. Mude `.param ALFA=0.5` para outro valor e veja `V(pot)` acompanhar.

Os modelos do ESP32 e da OLED em `modelos_simulacao.lib` são simplificados (regulador ideal e entradas de alta impedância). Eles servem para o circuito fechar e simular, não representam o chip por dentro.
