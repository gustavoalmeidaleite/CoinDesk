#pragma once

// Ajustes de build (podem ser sobrescritos via -D no platformio.ini)
#ifndef USE_OLED
#define USE_OLED 1
#endif

#ifndef ENABLE_VEXT_CTRL
#define ENABLE_VEXT_CTRL 1
#endif

// Atualizacao do preco
constexpr unsigned long PRICE_UPDATE_INTERVAL_MS = 15000;

// Ativo e moeda (Coinbase Spot)
constexpr const char* PRICE_SYMBOL = "BTC";
constexpr const char* PRICE_CURRENCY = "USD";

// OLED (Heltec WiFi LoRa 32 V3)
// Pinagem conforme pinmap oficial.
constexpr int OLED_SDA = 17;
constexpr int OLED_SCL = 18;
constexpr int OLED_RST = 21;
constexpr int PIN_VEXT_CTRL = 36;

// Serial
constexpr unsigned long SERIAL_BAUD = 115200;
