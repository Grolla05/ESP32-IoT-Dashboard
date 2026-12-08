#include "taxa.h"

ControleTaxa::ControleTaxa(uint32_t periodoMs)
    : periodo_(periodoMs == 0 ? 1 : periodoMs), proximo_(0), iniciado_(false) {}

bool ControleTaxa::pronto(uint32_t agora) {
  if (!iniciado_) {
    iniciado_ = true;
    proximo_ = agora + periodo_;
    return true;
  }
  if ((int32_t)(agora - proximo_) < 0) return false;
  proximo_ += periodo_;
  if ((int32_t)(agora - proximo_) >= 0) proximo_ = agora + periodo_;  // atrasou demais
  return true;
}

uint8_t EstatisticaEnvio::percentualDescarte() const {
  const uint32_t total = enviados + descartados;
  if (total == 0) return 0;
  return (uint8_t)(((uint64_t)descartados * 100 + total / 2) / total);
}

bool deveTransmitir(bool horaDeEnviar, uint32_t clientes, bool filaLivre) {
  return horaDeEnviar && clientes > 0 && filaLivre;
}
