// ================================================================
//  main.cpp — Firmware principal do projeto PICO
//  Placa    : Raspberry Pi Pico (RP2040)
//  Framework: Arduino (C++)
//  Descricao: Piscar LED interno (GPIO25) de forma nao-bloqueante
//             usando millis(). PROIBIDO uso de delay().
// ================================================================

#include "config.h"
#include "sensors.h"
#include <Arduino.h>

// ----------------------------------------------------------------
//  Variaveis de controle de estado do LED
// ----------------------------------------------------------------
static bool     estadoLED          = LOW;   // Estado atual do LED
static uint32_t ultimoToggleLED    = 0;     // Timestamp do ultimo toggle
static uint32_t ultimoLogSerial    = 0;     // Timestamp do ultimo log

// ================================================================
//  IMPLEMENTACAO DAS FUNCOES DECLARADAS EM sensors.h
// ================================================================

// ----------------------------------------------------------------
//  initLED — Configura o pino do LED como saida e o desliga
// ----------------------------------------------------------------
void initLED() {
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
    estadoLED = LOW;
    Serial.println("[INFO] LED inicializado no pino " + String(LED_PIN));
}

// ----------------------------------------------------------------
//  atualizarLED — Alterna LED a cada LED_INTERVALO_MS (millis)
// ----------------------------------------------------------------
void atualizarLED() {
    uint32_t agora = millis();

    if ((agora - ultimoToggleLED) >= LED_INTERVALO_MS) {
        ultimoToggleLED = agora;

        estadoLED = !estadoLED;
        digitalWrite(LED_PIN, estadoLED ? HIGH : LOW);
    }
}

// ----------------------------------------------------------------
//  logEstadoLED — Emite log periodico do estado do LED
// ----------------------------------------------------------------
void logEstadoLED() {
    uint32_t agora = millis();

    if ((agora - ultimoLogSerial) >= LOG_INTERVALO_MS) {
        ultimoLogSerial = agora;

        if (estadoLED) {
            Serial.println("[INFO] LED: LIGADO");
        } else {
            Serial.println("[INFO] LED: DESLIGADO");
        }
    }
}

// ================================================================
//  PROTECAO DE COMPILACAO: firmware ativo apenas fora dos testes
// ================================================================
#ifdef PIO_UNIT_TESTING
    // Modo de teste: setup() e loop() nao sao compilados aqui.
    // O runner de testes assume o controle via test/test_main.cpp.
#else

// ----------------------------------------------------------------
//  setup — Executado uma vez na inicializacao
// ----------------------------------------------------------------
void setup() {
    Serial.begin(115200);

    // Aguarda Serial ficar disponivel (necessario no Pico via USB)
    uint32_t inicio = millis();
    while (!Serial && (millis() - inicio) < 3000UL) {
        // Espera ate 3s pela Serial USB sem bloquear indefinidamente
    }

    Serial.println("[INFO] ==================================");
    Serial.println("[INFO]  Projeto PICO — Raspberry Pi Pico");
    Serial.println("[INFO]  Firmware: piscar LED interno");
    Serial.println("[INFO] ==================================");

    initLED();

    Serial.println("[INFO] Setup concluido. Iniciando loop.");
}

// ----------------------------------------------------------------
//  loop — Executado continuamente apos setup()
//  PROIBIDO: delay() | OBRIGATORIO: millis() para temporizacao
// ----------------------------------------------------------------
void loop() {
    atualizarLED();
    logEstadoLED();
}

#endif // PIO_UNIT_TESTING
