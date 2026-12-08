#include <string.h>
#include "unity.h"
#include "frame_json.h"

void setUp() {}
void tearDown() {}

static Frame F(uint32_t t, uint8_t ldr, uint8_t pot, uint16_t lmv, uint16_t pmv) {
  Frame f;
  f.t = t;
  f.ldr = ldr;
  f.pot = pot;
  f.ldrMv = lmv;
  f.potMv = pmv;
  return f;
}

static void test_frame_formato_exato() {
  char buf[FRAME_JSON_MAX];
  const size_t n = serializaFrame(F(12345, 57, 12, 1881, 396), buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("{\"t\":12345,\"ldr\":57,\"pot\":12,\"ldrMv\":1881,\"potMv\":396}", buf);
  TEST_ASSERT_EQUAL_size_t(strlen(buf), n);
}

static void test_frame_pior_caso_cabe_no_buffer_maximo() {
  char buf[FRAME_JSON_MAX];
  const size_t n = serializaFrame(F(0xFFFFFFFFu, 100, 100, 65535, 65535), buf, sizeof buf);
  TEST_ASSERT_TRUE(n > 0);
  TEST_ASSERT_TRUE(n < FRAME_JSON_MAX);
  TEST_ASSERT_EQUAL_STRING(
      "{\"t\":4294967295,\"ldr\":100,\"pot\":100,\"ldrMv\":65535,\"potMv\":65535}", buf);
}

static void test_frame_buffer_pequeno_devolve_zero() {
  char buf[16];
  TEST_ASSERT_EQUAL_size_t(0, serializaFrame(F(1, 2, 3, 4, 5), buf, sizeof buf));
  TEST_ASSERT_EQUAL_STRING("", buf);
  TEST_ASSERT_EQUAL_size_t(0, serializaFrame(F(1, 2, 3, 4, 5), nullptr, 80));
}

static void test_frame_tamanho_exato_limite() {
  // "{"t":1,"ldr":2,"pot":3,"ldrMv":4,"potMv":5}" tem 43 chars -> precisa de 44
  char buf[64];
  TEST_ASSERT_EQUAL_size_t(0, serializaFrame(F(1, 2, 3, 4, 5), buf, 43));
  TEST_ASSERT_EQUAL_size_t(43, serializaFrame(F(1, 2, 3, 4, 5), buf, 44));
}

static_assert(tamanhoMaximoHistorico(0) == 12, "cabecalho+rodape+NUL");

static void test_historico_vazio() {
  Historico h(60000);
  char buf[32];
  TEST_ASSERT_EQUAL_size_t(11, serializaHistorico(h, buf, sizeof buf));
  TEST_ASSERT_EQUAL_STRING("{\"hist\":[]}", buf);
}

static void test_historico_com_pontos() {
  Historico h(60000);
  Ponto a = {1000, 40, 5};
  Ponto b = {1200, 41, 6};
  h.adiciona(a);
  h.adiciona(b);
  char buf[64];
  serializaHistorico(h, buf, sizeof buf);
  TEST_ASSERT_EQUAL_STRING("{\"hist\":[[1000,40,5],[1200,41,6]]}", buf);
}

static void test_historico_cheio_cabe_no_tamanho_maximo() {
  Historico h(0xFFFFFFFFu);
  for (uint32_t i = 0; i < Historico::CAP; i++) {
    Ponto p = {0xFFFFFFFFu - Historico::CAP + i, 100, 100};
    h.adiciona(p);
  }
  const size_t cap = tamanhoMaximoHistorico(h.tamanho());
  static char buf[16384];
  TEST_ASSERT_TRUE(cap <= sizeof buf);
  const size_t n = serializaHistorico(h, buf, cap);
  TEST_ASSERT_TRUE(n > 0);
  TEST_ASSERT_TRUE(n < cap);
  TEST_ASSERT_EQUAL_size_t(strlen(buf), n);
  TEST_ASSERT_EQUAL_CHAR('}', buf[n - 1]);
}

static void test_historico_nao_cabe_devolve_zero() {
  Historico h(60000);
  Ponto a = {123456, 40, 5};
  h.adiciona(a);
  char buf[16];
  TEST_ASSERT_EQUAL_size_t(0, serializaHistorico(h, buf, sizeof buf));
  TEST_ASSERT_EQUAL_STRING("", buf);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_frame_formato_exato);
  RUN_TEST(test_frame_pior_caso_cabe_no_buffer_maximo);
  RUN_TEST(test_frame_buffer_pequeno_devolve_zero);
  RUN_TEST(test_frame_tamanho_exato_limite);
  RUN_TEST(test_historico_vazio);
  RUN_TEST(test_historico_com_pontos);
  RUN_TEST(test_historico_cheio_cabe_no_tamanho_maximo);
  RUN_TEST(test_historico_nao_cabe_devolve_zero);
  return UNITY_END();
}
