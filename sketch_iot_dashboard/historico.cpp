#include "historico.h"

Historico::Historico(uint32_t janelaMs) : inicio_(0), n_(0), janela_(janelaMs) {}

void Historico::adiciona(const Ponto& p) {
  if (n_ == CAP) {
    inicio_ = (uint16_t)((inicio_ + 1) % CAP);
    n_--;
  }
  buf_[(inicio_ + n_) % CAP] = p;
  n_++;
  podaAte(p.t);
}

void Historico::podaAte(uint32_t agora) {
  while (n_ > 0 && (uint32_t)(agora - buf_[inicio_].t) > janela_) {
    inicio_ = (uint16_t)((inicio_ + 1) % CAP);
    n_--;
  }
}

const Ponto& Historico::ponto(uint16_t i) const {
  if (n_ == 0) return buf_[0];
  if (i >= n_) i = (uint16_t)(n_ - 1);
  return buf_[(inicio_ + i) % CAP];
}

uint8_t Historico::valor(uint16_t i, Canal c) const {
  const Ponto& p = ponto(i);
  return c == CANAL_LDR ? p.ldr : p.pot;
}

Resumo Historico::resumo(Canal c) const {
  Resumo r;
  if (n_ == 0) return r;
  uint32_t soma = 0;
  r.minimo = 255;
  for (uint16_t i = 0; i < n_; i++) {
    const uint8_t v = valor(i, c);
    if (v < r.minimo) r.minimo = v;
    if (v > r.maximo) r.maximo = v;
    soma += v;
  }
  r.media = (uint8_t)((soma + n_ / 2) / n_);
  return r;
}

int32_t indiceDecimado(uint16_t coluna, uint16_t colunas, uint16_t n) {
  if (n == 0 || colunas == 0 || coluna >= colunas) return -1;
  if (n <= colunas) {
    const uint16_t vazias = (uint16_t)(colunas - n);
    return coluna < vazias ? -1 : (int32_t)(coluna - vazias);
  }
  // Espalha as colunas pelo histórico; a última coluna é sempre o ponto mais recente.
  if (colunas == 1) return n - 1;
  return (int32_t)(((uint32_t)coluna * (n - 1)) / (colunas - 1));
}
