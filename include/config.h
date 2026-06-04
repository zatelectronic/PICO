#pragma once

// ================================================================
//  config.h — Definicoes de pinos e constantes do projeto PICO
//  Placa : Raspberry Pi Pico (RP2040)
//  Autor : Projeto PICO
// ================================================================

// ----------------------------------------------------------------
//  MAPEAMENTO DE PINOS
// ----------------------------------------------------------------

// LED interno da placa (GPIO25 = LED_BUILTIN no Raspberry Pi Pico)
#define LED_PIN   25

// ----------------------------------------------------------------
//  CONSTANTES DE TEMPORIZACAO (em milissegundos)
// ----------------------------------------------------------------

// Intervalo de piscar do LED (tempo ligado = tempo desligado)
#define LED_INTERVALO_MS   500UL

// Intervalo de log serial
#define LOG_INTERVALO_MS   2000UL
