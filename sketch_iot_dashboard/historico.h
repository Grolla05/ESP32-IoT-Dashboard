#pragma once
// Janela de histórico (últimos N ms) em buffer circular de tamanho fixo.
// Alimenta o gráfico de quem acabou de conectar e o mini-gráfico da OLED.
// C++ puro: testado em tests/test_historico.cpp.
#include <stdint.h>

struct Ponto {
  uint32_t t;   // millis() da amostra
  uint8_t ldr;  // 0..100 %
  uint8_t pot;  // 0..100 %
};

enum Canal : uint8_t { CANAL_LDR = 0, CANAL_POT = 1 };

struct Resumo {
  uint8_t minimo = 0;
  uint8_t maximo = 0;
  uint8_t media = 0;
};

class Historico {
 public:
  // 60 s a 200 ms = 300 pontos; folga para jitter do loop.
  static const uint16_t CAP = 320;

  explicit Historico(uint32_t janelaMs);
  // Insere (descartando o mais antigo se lotado) e poda o que saiu da janela.
  void adiciona(const Ponto& p);
  // Remove pontos com idade > janela em relação a 'agora'.
  void podaAte(uint32_t agora);
  void limpa() { inicio_ = 0; n_ = 0; }

  uint16_t tamanho() const { return n_; }
  bool vazio() const { return n_ == 0; }
  uint32_t janela() const { return janela_; }
  // i = 0 é o mais antigo; i = tamanho()-1 o mais recente. Fora da faixa: o mais recente.
  const Ponto& ponto(uint16_t i) const;
  uint8_t valor(uint16_t i, Canal c) const;
  Resumo resumo(Canal c) const;

 private:
  Ponto buf_[CAP];
  uint16_t inicio_;
  uint16_t n_;
  uint32_t janela_;
};

// Para desenhar n pontos em 'colunas' pixels: índice do ponto da coluna 'coluna'.
// Com menos pontos que colunas, os pontos ficam alinhados à direita
// (devolve -1 para colunas vazias à esquerda).
int32_t indiceDecimado(uint16_t coluna, uint16_t colunas, uint16_t n);
