#pragma once
// Amostragem e filtro dos sensores analógicos (LDR e potenciômetro).
// C++ puro, sem Arduino.h: testado no PC (tests/test_amostragem.cpp).
#include <stdint.h>

// Converte milivolts em 0..100 % dentro da faixa [mvMin, mvMax], com saturação.
// Faixa inválida (mvMax <= mvMin) devolve 0.
uint8_t mvParaPercentual(uint32_t mv, uint32_t mvMin, uint32_t mvMax);

// Média móvel de janela fixa (até CAP amostras). Suaviza o ruído do ADC do ESP32.
class MediaMovel {
 public:
  static const uint8_t CAP = 32;

  explicit MediaMovel(uint8_t janela);
  // Insere uma amostra e devolve a média atual (arredondada).
  uint16_t adiciona(uint16_t valor);
  uint16_t media() const;
  uint8_t contagem() const { return n_; }
  uint8_t janela() const { return janela_; }
  void zera();

 private:
  uint16_t buf_[CAP];
  uint8_t janela_;
  uint8_t idx_;
  uint8_t n_;
  uint32_t soma_;
};
