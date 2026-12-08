#include "amostragem.h"

uint8_t mvParaPercentual(uint32_t mv, uint32_t mvMin, uint32_t mvMax) {
  if (mvMax <= mvMin || mv <= mvMin) return 0;
  if (mv >= mvMax) return 100;
  const uint32_t faixa = mvMax - mvMin;
  return (uint8_t)(((mv - mvMin) * 100UL + faixa / 2) / faixa);
}

MediaMovel::MediaMovel(uint8_t janela)
    : janela_(janela == 0 ? 1 : (janela > CAP ? CAP : janela)) {
  zera();
}

void MediaMovel::zera() {
  idx_ = 0;
  n_ = 0;
  soma_ = 0;
  for (uint8_t i = 0; i < CAP; i++) buf_[i] = 0;
}

uint16_t MediaMovel::adiciona(uint16_t valor) {
  if (n_ == janela_) {
    soma_ -= buf_[idx_];  // janela cheia: sai a amostra mais antiga
  } else {
    n_++;
  }
  buf_[idx_] = valor;
  soma_ += valor;
  idx_ = (uint8_t)((idx_ + 1) % janela_);
  return media();
}

uint16_t MediaMovel::media() const {
  if (n_ == 0) return 0;
  return (uint16_t)((soma_ + n_ / 2) / n_);
}
