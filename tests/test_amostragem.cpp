#include "unity.h"
#include "amostragem.h"

void setUp() {}
void tearDown() {}

static void test_percentual_extremos_e_saturacao() {
  TEST_ASSERT_EQUAL_UINT8(0, mvParaPercentual(0, 0, 3100));
  TEST_ASSERT_EQUAL_UINT8(100, mvParaPercentual(3100, 0, 3100));
  TEST_ASSERT_EQUAL_UINT8(100, mvParaPercentual(3300, 0, 3100));  // acima satura
  TEST_ASSERT_EQUAL_UINT8(0, mvParaPercentual(50, 100, 3100));     // abaixo satura
}

static void test_percentual_meio_e_arredondamento() {
  TEST_ASSERT_EQUAL_UINT8(50, mvParaPercentual(1550, 0, 3100));
  TEST_ASSERT_EQUAL_UINT8(50, mvParaPercentual(1600, 100, 3100));
  TEST_ASSERT_EQUAL_UINT8(1, mvParaPercentual(16, 0, 3100));   // 0,516 % -> 1
  TEST_ASSERT_EQUAL_UINT8(0, mvParaPercentual(15, 0, 3100));   // 0,48 % -> 0
}

static void test_percentual_faixa_invalida() {
  TEST_ASSERT_EQUAL_UINT8(0, mvParaPercentual(1000, 3100, 3100));
  TEST_ASSERT_EQUAL_UINT8(0, mvParaPercentual(1000, 3100, 100));
}

static void test_media_vazia_e_enchendo() {
  MediaMovel m(4);
  TEST_ASSERT_EQUAL_UINT16(0, m.media());
  TEST_ASSERT_EQUAL_UINT16(100, m.adiciona(100));
  TEST_ASSERT_EQUAL_UINT16(150, m.adiciona(200));
  TEST_ASSERT_EQUAL_UINT16(200, m.adiciona(300));
  TEST_ASSERT_EQUAL_UINT8(3, m.contagem());
}

static void test_media_janela_desliza() {
  MediaMovel m(4);
  for (int i = 0; i < 4; i++) m.adiciona(1000);
  TEST_ASSERT_EQUAL_UINT16(1000, m.media());
  m.adiciona(0);  // sai um 1000
  TEST_ASSERT_EQUAL_UINT16(750, m.media());
  for (int i = 0; i < 3; i++) m.adiciona(0);
  TEST_ASSERT_EQUAL_UINT16(0, m.media());
  TEST_ASSERT_EQUAL_UINT8(4, m.contagem());
}

static void test_media_suaviza_ruido() {
  MediaMovel m(10);
  // ruído de +-50 mV em torno de 1500
  for (int i = 0; i < 100; i++) m.adiciona((uint16_t)(i % 2 ? 1550 : 1450));
  TEST_ASSERT_EQUAL_UINT16(1500, m.media());
}

static void test_media_arredonda() {
  MediaMovel m(2);
  m.adiciona(1);
  TEST_ASSERT_EQUAL_UINT16(2, m.adiciona(2));  // 1,5 -> 2
}

static void test_media_janela_limitada_e_zero() {
  MediaMovel grande(200);
  TEST_ASSERT_EQUAL_UINT8(MediaMovel::CAP, grande.janela());
  MediaMovel zero(0);
  TEST_ASSERT_EQUAL_UINT8(1, zero.janela());
  zero.adiciona(10);
  TEST_ASSERT_EQUAL_UINT16(20, zero.adiciona(20));
}

static void test_media_sem_overflow_com_valores_maximos() {
  MediaMovel m(MediaMovel::CAP);
  for (int i = 0; i < 100; i++) m.adiciona(65535);
  TEST_ASSERT_EQUAL_UINT16(65535, m.media());
}

static void test_media_zera() {
  MediaMovel m(3);
  m.adiciona(900);
  m.zera();
  TEST_ASSERT_EQUAL_UINT8(0, m.contagem());
  TEST_ASSERT_EQUAL_UINT16(30, m.adiciona(30));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_percentual_extremos_e_saturacao);
  RUN_TEST(test_percentual_meio_e_arredondamento);
  RUN_TEST(test_percentual_faixa_invalida);
  RUN_TEST(test_media_vazia_e_enchendo);
  RUN_TEST(test_media_janela_desliza);
  RUN_TEST(test_media_suaviza_ruido);
  RUN_TEST(test_media_arredonda);
  RUN_TEST(test_media_janela_limitada_e_zero);
  RUN_TEST(test_media_sem_overflow_com_valores_maximos);
  RUN_TEST(test_media_zera);
  return UNITY_END();
}
