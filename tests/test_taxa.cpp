#include "unity.h"
#include "taxa.h"

void setUp() {}
void tearDown() {}

static void test_primeira_chamada_envia() {
  ControleTaxa c(200);
  TEST_ASSERT_TRUE(c.pronto(12345));
  TEST_ASSERT_FALSE(c.pronto(12345));
}

static void test_cadencia_200ms() {
  ControleTaxa c(200);
  TEST_ASSERT_TRUE(c.pronto(0));
  TEST_ASSERT_FALSE(c.pronto(199));
  TEST_ASSERT_TRUE(c.pronto(200));
  TEST_ASSERT_FALSE(c.pronto(201));
  TEST_ASSERT_TRUE(c.pronto(400));
}

static void test_cinco_frames_por_segundo_com_loop_de_1ms() {
  ControleTaxa c(200);
  int envios = 0;
  for (uint32_t t = 0; t < 10000; t++) envios += c.pronto(t) ? 1 : 0;
  TEST_ASSERT_EQUAL_INT(50, envios);
}

static void test_sem_deriva_com_jitter() {
  // Loop que só chega a cada 7 ms: a cadência média continua 200 ms.
  ControleTaxa c(200);
  int envios = 0;
  for (uint32_t t = 0; t < 20000; t += 7) envios += c.pronto(t) ? 1 : 0;
  TEST_ASSERT_INT_WITHIN(1, 100, envios);
}

static void test_atraso_grande_nao_gera_rajada() {
  ControleTaxa c(200);
  TEST_ASSERT_TRUE(c.pronto(0));
  TEST_ASSERT_TRUE(c.pronto(1500));   // loop travou 1,5 s
  TEST_ASSERT_FALSE(c.pronto(1501));  // nada de 7 envios atrasados
  TEST_ASSERT_FALSE(c.pronto(1699));
  TEST_ASSERT_TRUE(c.pronto(1700));
}

static void test_virada_do_millis() {
  ControleTaxa c(200);
  const uint32_t quase = 0xFFFFFFFFu - 100;
  TEST_ASSERT_TRUE(c.pronto(quase));
  TEST_ASSERT_FALSE(c.pronto(0xFFFFFFFFu));
  TEST_ASSERT_FALSE(c.pronto(98));
  TEST_ASSERT_TRUE(c.pronto(99));  // quase + 200 com overflow
}

static void test_reinicia() {
  ControleTaxa c(200);
  TEST_ASSERT_TRUE(c.pronto(0));
  c.reinicia();
  TEST_ASSERT_TRUE(c.pronto(10));
}

static void test_periodo_zero_vira_1ms() {
  ControleTaxa c(0);
  TEST_ASSERT_EQUAL_UINT32(1, c.periodo());
}

static void test_estatistica() {
  EstatisticaEnvio e;
  TEST_ASSERT_EQUAL_UINT8(0, e.percentualDescarte());
  for (int i = 0; i < 9; i++) e.registra(true);
  e.registra(false);
  TEST_ASSERT_EQUAL_UINT32(9, e.enviados);
  TEST_ASSERT_EQUAL_UINT32(1, e.descartados);
  TEST_ASSERT_EQUAL_UINT8(10, e.percentualDescarte());
}

static void test_deve_transmitir() {
  TEST_ASSERT_TRUE(deveTransmitir(true, 1, true));
  TEST_ASSERT_FALSE(deveTransmitir(false, 1, true));  // fora de hora
  TEST_ASSERT_FALSE(deveTransmitir(true, 0, true));   // ninguém ouvindo
  TEST_ASSERT_FALSE(deveTransmitir(true, 3, false));  // fila cheia
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_primeira_chamada_envia);
  RUN_TEST(test_cadencia_200ms);
  RUN_TEST(test_cinco_frames_por_segundo_com_loop_de_1ms);
  RUN_TEST(test_sem_deriva_com_jitter);
  RUN_TEST(test_atraso_grande_nao_gera_rajada);
  RUN_TEST(test_virada_do_millis);
  RUN_TEST(test_reinicia);
  RUN_TEST(test_periodo_zero_vira_1ms);
  RUN_TEST(test_estatistica);
  RUN_TEST(test_deve_transmitir);
  return UNITY_END();
}
