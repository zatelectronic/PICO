// ================================================================
//  test/test_main.cpp — Testes unitarios Unity para projeto PICO
//  Placa    : Raspberry Pi Pico (RP2040)
//  Framework: Arduino + Unity (nativo PlatformIO)
//  Nota     : Nao requer unity_config.h
// ================================================================

#include <Arduino.h>
#include <unity.h>
#include "config.h"

// ================================================================
//  DEFINICOES DE PINOS E CONSTANTES — espelhadas para os testes
// ================================================================

// ----------------------------------------------------------------
//  setUp — Chamado antes de cada teste (obrigatorio pelo Unity)
// ----------------------------------------------------------------
void setUp() {
    // Inicializa o pino do LED antes de cada teste
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
}

// ----------------------------------------------------------------
//  tearDown — Chamado apos cada teste (obrigatorio pelo Unity)
// ----------------------------------------------------------------
void tearDown() {
    // Garante que o LED fica desligado ao final de cada teste
    digitalWrite(LED_PIN, LOW);
}

// ----------------------------------------------------------------
//  test_led_pin_definido
//  Verifica se o pino do LED esta definido corretamente (GPIO25)
// ----------------------------------------------------------------
void test_led_pin_definido() {
    TEST_ASSERT_EQUAL_INT(25, LED_PIN);
}

// ----------------------------------------------------------------
//  test_led_intervalo_definido
//  Verifica se o intervalo de piscar esta definido e e valido
// ----------------------------------------------------------------
void test_led_intervalo_definido() {
    TEST_ASSERT_GREATER_THAN(0, (int)LED_INTERVALO_MS);
    TEST_ASSERT_EQUAL_UINT32(500UL, LED_INTERVALO_MS);
}

// ----------------------------------------------------------------
//  test_led_log_intervalo_definido
//  Verifica se o intervalo de log esta definido e e valido
// ----------------------------------------------------------------
void test_led_log_intervalo_definido() {
    TEST_ASSERT_GREATER_THAN(0, (int)LOG_INTERVALO_MS);
    TEST_ASSERT_EQUAL_UINT32(2000UL, LOG_INTERVALO_MS);
}

// ----------------------------------------------------------------
//  test_led_output_liga
//  Verifica se o pino responde corretamente ao HIGH
// ----------------------------------------------------------------
void test_led_output_liga() {
    digitalWrite(LED_PIN, HIGH);
    // Leitura do nivel logico do pino de saida via registrador
    // No Pico com arduino-pico core, digitalRead em saida retorna
    // o estado do latch de saida
    int nivel = digitalRead(LED_PIN);
    TEST_ASSERT_EQUAL_INT(HIGH, nivel);
}

// ----------------------------------------------------------------
//  test_led_output_desliga
//  Verifica se o pino responde corretamente ao LOW
// ----------------------------------------------------------------
void test_led_output_desliga() {
    digitalWrite(LED_PIN, HIGH);  // Liga primeiro
    digitalWrite(LED_PIN, LOW);   // Depois desliga
    int nivel = digitalRead(LED_PIN);
    TEST_ASSERT_EQUAL_INT(LOW, nivel);
}

// ----------------------------------------------------------------
//  test_millis_avanca
//  Verifica que millis() esta funcionando (nao retorna sempre 0)
// ----------------------------------------------------------------
void test_millis_avanca() {
    uint32_t t0 = millis();
    delay(10); // Unica excecao: delay permitido apenas em testes
    uint32_t t1 = millis();
    TEST_ASSERT_GREATER_THAN(t0, t1);
}

// ================================================================
//  setup — Ponto de entrada dos testes no Pico (Arduino-Pico)
// ================================================================
void setup() {
    Serial.begin(115200);

    // Aguarda Serial USB ficar disponivel
    uint32_t inicio = millis();
    while (!Serial && (millis() - inicio) < 3000UL) {}

    delay(100); // Estabilizacao da Serial antes do runner

    UNITY_BEGIN();

    RUN_TEST(test_led_pin_definido);
    RUN_TEST(test_led_intervalo_definido);
    RUN_TEST(test_led_log_intervalo_definido);
    RUN_TEST(test_led_output_liga);
    RUN_TEST(test_led_output_desliga);
    RUN_TEST(test_millis_avanca);

    UNITY_END();
}

// ----------------------------------------------------------------
//  loop — Vazio: runner Unity nao precisa de loop continuo
// ----------------------------------------------------------------
void loop() {
    // Intencionalmente vazio — testes rodam uma vez em setup()
}
