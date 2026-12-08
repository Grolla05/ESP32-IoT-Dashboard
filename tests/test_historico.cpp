#include "unity.h"
#include "historico.h"

void setUp() {}
void tearDown() {}

static Ponto P(uint32_t t, uint8_t ldr, uint8_t pot) {
  Ponto p;
  p.t = t;
  p.ldr = ldr;
  p.pot = pot;
  return p;
}

static void test_vazio() {
  Historico h(60000);
  TEST_ASSERT_TRUE(h.vazio());
  TEST_ASSERT_EQUAL_UINT16(0, h.tamanho());
  Resumo r = h.resumo(CANAL_LDR);
  TEST_ASSERT_EQUAL_UINT8(0, r.maximo);
}

static void test_ordem_mais_antigo_primeiro() {
  Historico h(60000);
  h.adiciona(P(0, 1, 10));
  h.adiciona(P(200, 2, 20));
  h.adiciona(P(400, 3, 30));
  TEST_ASSERT_EQUAL_UINT16(3, h.tamanho());
  TEST_ASSERT_EQUAL_UINT32(0, h.ponto(0).t);
  TEST_ASSERT_EQUAL_UINT32(400, h.ponto(2).t);
  TEST_ASSERT_EQUAL_UINT8(20, h.valor(1, CANAL_POT));
  TEST_ASSERT_EQUAL_UINT8(2, h.valor(1, CANAL_LDR));
  TEST_ASSERT_EQUAL_UINT32(400, h.ponto(99).t);  // fora da faixa -> mais recente
}

static void test_janela_de_60s_a_200ms_tem_301_pontos() {
  Historico h(60000);
  for (uint32_t t = 0; t <= 120000; t += 200) h.adiciona(P(t, 50, 50));
  // idade <= 60 s: de 60000 a 120000 inclusive
  TEST_ASSERT_EQUAL_UINT16(301, h.tamanho());
  TEST_ASSERT_EQUAL_UINT32(60000, h.ponto(0).t);
  TEST_ASSERT_EQUAL_UINT32(120000, h.ponto(300).t);
}

static void test_poda_sem_novas_amostras() {
  Historico h(1000);
  h.adiciona(P(0, 1, 1));
  h.adiciona(P(500, 2, 2));
  h.podaAte(1200);  // o de t=0 tem 1200 ms
  TEST_ASSERT_EQUAL_UINT16(1, h.tamanho());
  h.podaAte(5000);
  TEST_ASSERT_TRUE(h.vazio());
}

static void test_capacidade_descarta_mais_antigo() {
  Historico h(0xFFFFFFFFu);  // janela "infinita": só a capacidade limita
  for (uint32_t i = 0; i < Historico::CAP + 10; i++) h.adiciona(P(i, (uint8_t)(i % 100), 0));
  TEST_ASSERT_EQUAL_UINT16(Historico::CAP, h.tamanho());
  TEST_ASSERT_EQUAL_UINT32(10, h.ponto(0).t);
  TEST_ASSERT_EQUAL_UINT32(Historico::CAP + 9, h.ponto(Historico::CAP - 1).t);
}

static void test_virada_do_millis() {
  Historico h(1000);
  h.adiciona(P(0xFFFFFF00u, 1, 1));  // 256 ms antes da virada
  h.adiciona(P(500, 2, 2));          // 756 ms depois
  TEST_ASSERT_EQUAL_UINT16(2, h.tamanho());
  h.adiciona(P(800, 3, 3));          // primeiro ponto com 1056 ms -> sai
  TEST_ASSERT_EQUAL_UINT16(2, h.tamanho());
  TEST_ASSERT_EQUAL_UINT32(500, h.ponto(0).t);
}

static void test_resumo() {
  Historico h(60000);
  h.adiciona(P(0, 10, 90));
  h.adiciona(P(200, 30, 80));
  h.adiciona(P(400, 21, 70));
  Resumo l = h.resumo(CANAL_LDR);
  TEST_ASSERT_EQUAL_UINT8(10, l.minimo);
  TEST_ASSERT_EQUAL_UINT8(30, l.maximo);
  TEST_ASSERT_EQUAL_UINT8(20, l.media);  // 61/3 = 20,3
  Resumo p = h.resumo(CANAL_POT);
  TEST_ASSERT_EQUAL_UINT8(70, p.minimo);
  TEST_ASSERT_EQUAL_UINT8(90, p.maximo);
  TEST_ASSERT_EQUAL_UINT8(80, p.media);
}

static void test_limpa() {
  Historico h(60000);
  h.adiciona(P(0, 1, 1));
  h.limpa();
  TEST_ASSERT_TRUE(h.vazio());
  h.adiciona(P(10, 5, 5));
  TEST_ASSERT_EQUAL_UINT32(10, h.ponto(0).t);
}

static void test_decimacao_poucos_pontos_alinha_a_direita() {
  // 3 pontos em 5 colunas: colunas 0 e 1 vazias
  TEST_ASSERT_EQUAL_INT32(-1, indiceDecimado(0, 5, 3));
  TEST_ASSERT_EQUAL_INT32(-1, indiceDecimado(1, 5, 3));
  TEST_ASSERT_EQUAL_INT32(0, indiceDecimado(2, 5, 3));
  TEST_ASSERT_EQUAL_INT32(2, indiceDecimado(4, 5, 3));
}

static void test_decimacao_muitos_pontos() {
  // 300 pontos em 128 colunas: começa no mais antigo, termina no mais recente, cresce
  TEST_ASSERT_EQUAL_INT32(0, indiceDecimado(0, 128, 300));
  TEST_ASSERT_EQUAL_INT32(299, indiceDecimado(127, 128, 300));
  int32_t anterior = -1;
  for (uint16_t c = 0; c < 128; c++) {
    const int32_t i = indiceDecimado(c, 128, 300);
    TEST_ASSERT_TRUE(i > anterior);
    anterior = i;
  }
}

static void test_decimacao_casos_invalidos() {
  TEST_ASSERT_EQUAL_INT32(-1, indiceDecimado(0, 128, 0));
  TEST_ASSERT_EQUAL_INT32(-1, indiceDecimado(0, 0, 10));
  TEST_ASSERT_EQUAL_INT32(-1, indiceDecimado(128, 128, 300));
  TEST_ASSERT_EQUAL_INT32(9, indiceDecimado(0, 1, 10));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_vazio);
  RUN_TEST(test_ordem_mais_antigo_primeiro);
  RUN_TEST(test_janela_de_60s_a_200ms_tem_301_pontos);
  RUN_TEST(test_poda_sem_novas_amostras);
  RUN_TEST(test_capacidade_descarta_mais_antigo);
  RUN_TEST(test_virada_do_millis);
  RUN_TEST(test_resumo);
  RUN_TEST(test_limpa);
  RUN_TEST(test_decimacao_poucos_pontos_alinha_a_direita);
  RUN_TEST(test_decimacao_muitos_pontos);
  RUN_TEST(test_decimacao_casos_invalidos);
  return UNITY_END();
}
