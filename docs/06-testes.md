# 06 — Testes

## O que é testado

A lógica sem hardware (veja [04 — Arquitetura](04-arquitetura.md)) roda no PC com o framework **Unity** (vendorizado em `tests/vendor/unity/`). Rede, ADC real e OLED ficam para o teste na placa.

**Tabela 1 — Suítes**

| Arquivo | Testes | Cobre |
| --- | :---: | --- |
| [test_amostragem.cpp](../tests/test_amostragem.cpp) | 10 | mV → %, saturação, arredondamento, faixa inválida, média móvel enchendo/deslizando, ruído, janela limitada, sem overflow |
| [test_historico.cpp](../tests/test_historico.cpp) | 11 | Ordem, janela de 60 s a 200 ms (301 pontos), poda, capacidade, virada do `millis()`, resumo, decimação para a OLED |
| [test_frame_json.cpp](../tests/test_frame_json.cpp) | 8 | Formato exato do frame, pior caso cabe no buffer, buffer pequeno devolve 0, histórico vazio/cheio |
| [test_taxa.cpp](../tests/test_taxa.cpp) | 10 | 5 frames/s, jitter sem deriva, atraso sem rajada, virada do `millis()`, estatística de descarte, `deveTransmitir` |
| **Total** | **39** | |

## Como rodar

```bash
make -C tests            # Linux / macOS / CI
mingw32-make -C tests    # Windows (MSYS2 UCRT64)
```

O `Makefile` compila cada `tests/test_*.cpp` junto com todos os `.cpp` do sketch (`-std=c++17 -Wall -Wextra -Werror`), roda um por um e para no primeiro que falhar. Saída esperada: `Todos os testes passaram.`

## CI

O workflow [`.github/workflows/ci.yml`](../.github/workflows/ci.yml) roda em todo push e pull request:

1. **Testes unitários (host):** `make -C tests`.
2. **Compilar firmware (ESP32):** copia `secrets_example.h` para `secrets.h` e roda `arduino-cli compile --profile ci`, com core e bibliotecas fixados no `sketch.yaml`.

## Como adicionar um teste

1. Coloque a lógica nova num `.h/.cpp` do sketch, **sem** `Arduino.h`, com o tempo como parâmetro.
2. Crie `tests/test_<modulo>.cpp` com `setUp()`, `tearDown()`, funções `static void test_...()` e um `main()` com `UNITY_BEGIN()`, `RUN_TEST(...)` e `return UNITY_END();`.
3. Rode `mingw32-make -C tests`. O `Makefile` descobre o arquivo sozinho.
