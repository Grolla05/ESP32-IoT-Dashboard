#pragma once
// Controle de taxa de envio (broadcast WebSocket a cada N ms) sem acumular atraso.
// C++ puro, tempo entra como parâmetro: testado em tests/test_taxa.cpp.
#include <stdint.h>

class ControleTaxa {
 public:
  explicit ControleTaxa(uint32_t periodoMs);
  // true no máximo uma vez por período. A primeira chamada é sempre true.
  // Mantém a cadência fixa (sem deriva) e, se o loop atrasar mais de um
  // período, ressincroniza em vez de disparar vários envios seguidos.
  // Seguro na virada do millis() (~49 dias).
  bool pronto(uint32_t agora);
  uint32_t periodo() const { return periodo_; }
  void reinicia() { iniciado_ = false; }

 private:
  uint32_t periodo_;
  uint32_t proximo_;
  bool iniciado_;
};

// Contadores de frames enviados/descartados (fila do WebSocket cheia ou sem clientes).
struct EstatisticaEnvio {
  uint32_t enviados = 0;
  uint32_t descartados = 0;
  void registra(bool enviou) { enviou ? enviados++ : descartados++; }
  // Percentual de descarte arredondado (0 quando nada foi tentado).
  uint8_t percentualDescarte() const;
};

// Decide se um frame deve sair agora: só quando chegou a hora, há cliente
// conectado e a fila de todos os clientes tem espaço.
bool deveTransmitir(bool horaDeEnviar, uint32_t clientes, bool filaLivre);
