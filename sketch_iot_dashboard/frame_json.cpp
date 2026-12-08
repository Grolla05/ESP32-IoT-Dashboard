#include "frame_json.h"
#include <stdio.h>

size_t serializaFrame(const Frame& f, char* buf, size_t cap) {
  if (buf == nullptr || cap == 0) return 0;
  const int n = snprintf(buf, cap, "{\"t\":%lu,\"ldr\":%u,\"pot\":%u,\"ldrMv\":%u,\"potMv\":%u}",
                         (unsigned long)f.t, (unsigned)f.ldr, (unsigned)f.pot,
                         (unsigned)f.ldrMv, (unsigned)f.potMv);
  if (n < 0 || (size_t)n >= cap) {
    buf[0] = '\0';
    return 0;
  }
  return (size_t)n;
}


size_t serializaHistorico(const Historico& h, char* buf, size_t cap) {
  if (buf == nullptr || cap == 0) return 0;
  size_t usado = 0;
  int n = snprintf(buf, cap, "{\"hist\":[");
  if (n < 0 || (size_t)n >= cap) {
    buf[0] = '\0';
    return 0;
  }
  usado = (size_t)n;
  for (uint16_t i = 0; i < h.tamanho(); i++) {
    const Ponto& p = h.ponto(i);
    n = snprintf(buf + usado, cap - usado, "%s[%lu,%u,%u]", i == 0 ? "" : ",",
                 (unsigned long)p.t, (unsigned)p.ldr, (unsigned)p.pot);
    if (n < 0 || (size_t)n >= cap - usado) {
      buf[0] = '\0';
      return 0;
    }
    usado += (size_t)n;
  }
  n = snprintf(buf + usado, cap - usado, "]}");
  if (n < 0 || (size_t)n >= cap - usado) {
    buf[0] = '\0';
    return 0;
  }
  return usado + (size_t)n;
}
