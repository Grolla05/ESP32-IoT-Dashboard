#pragma once
// Serialização dos frames JSON enviados pelo WebSocket.
//   Frame ao vivo: {"t":12345,"ldr":57,"pot":12,"ldrMv":1881,"potMv":396}
//   Histórico:     {"hist":[[t,ldr,pot],[t,ldr,pot],...]}
// Feito com snprintf (sem alocação dinâmica, sem biblioteca) e testado em
// tests/test_frame_json.cpp.
#include <stddef.h>
#include <stdint.h>
#include "historico.h"

struct Frame {
  uint32_t t;      // millis() da amostra
  uint8_t ldr;     // 0..100 %
  uint8_t pot;     // 0..100 %
  uint16_t ldrMv;  // tensão filtrada no GPIO34
  uint16_t potMv;  // tensão filtrada no GPIO35
};

// Tamanho que comporta qualquer frame ao vivo (com o terminador).
const size_t FRAME_JSON_MAX = 80;

// Escreve o frame em buf. Devolve o tamanho (sem o '\0') ou 0 se não couber.
size_t serializaFrame(const Frame& f, char* buf, size_t cap);

// Pior caso de bytes (com '\0') para serializar n pontos de histórico:
// "{\"hist\":[" + n * "[4294967295,100,100]," + "]}" + '\0'.
// constexpr para dimensionar o buffer estático no .ino.
constexpr size_t tamanhoMaximoHistorico(uint16_t n) { return 9 + (size_t)n * 21 + 2 + 1; }

// Escreve o histórico inteiro (mais antigo primeiro). 0 se não couber.
size_t serializaHistorico(const Historico& h, char* buf, size_t cap);
