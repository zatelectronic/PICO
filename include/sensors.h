#pragma once

// ================================================================
//  sensors.h — Prototipos das funcoes do projeto PICO
//  Placa : Raspberry Pi Pico (RP2040)
// ================================================================

// ----------------------------------------------------------------
//  INICIALIZACAO
// ----------------------------------------------------------------

// Inicializa o pino do LED e configura o estado inicial
void initLED();

// ----------------------------------------------------------------
//  ATUALIZACAO NAO-BLOQUEANTE
// ----------------------------------------------------------------

// Alterna o estado do LED com base no intervalo definido em config.h
// Utiliza millis() — PROIBIDO uso de delay()
void atualizarLED();

// ----------------------------------------------------------------
//  LOG
// ----------------------------------------------------------------

// Emite log periodico do estado atual do LED via Serial
void logEstadoLED();
