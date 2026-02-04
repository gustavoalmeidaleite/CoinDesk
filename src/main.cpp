#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "display.h"
#include "price_fetcher.h"
#include "secrets.h"

#ifndef WIFI_SSID
#error "WIFI_SSID not defined. Copy include/secrets.h.example to include/secrets.h and fill it."
#endif
#ifndef WIFI_PASSWORD
#error "WIFI_PASSWORD not defined. Copy include/secrets.h.example to include/secrets.h and fill it."
#endif

namespace {
unsigned long last_update_ms = 0;
unsigned long last_wifi_attempt_ms = 0;

String wifi_status_str(wl_status_t status) {
  switch (status) {
    case WL_IDLE_STATUS: return "IDLE";
    case WL_NO_SSID_AVAIL: return "NO_SSID";
    case WL_SCAN_COMPLETED: return "SCAN_DONE";
    case WL_CONNECTED: return "CONNECTED";
    case WL_CONNECT_FAILED: return "CONNECT_FAILED";
    case WL_CONNECTION_LOST: return "CONN_LOST";
    case WL_DISCONNECTED: return "DISCONNECTED";
    default: return "UNKNOWN";
  }
}

void log_wifi_info() {
  Serial.printf("WiFi status: %s (%d)\n", wifi_status_str(WiFi.status()).c_str(), (int)WiFi.status());
  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("IP: %s\n", WiFi.localIP().toString().c_str());
    Serial.printf("GW: %s\n", WiFi.gatewayIP().toString().c_str());
    Serial.printf("DNS: %s\n", WiFi.dnsIP().toString().c_str());
    Serial.printf("RSSI: %d dBm\n", WiFi.RSSI());
  }
}

bool connect_wifi(unsigned long timeout_ms) {
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < timeout_ms) {
    delay(300);
  }

  return WiFi.status() == WL_CONNECTED;
}

bool sync_time(unsigned long timeout_ms) {
  configTime(0, 0, "pool.ntp.org", "time.nist.gov", "time.google.com");
  const unsigned long start = millis();
  time_t now = 0;
  while ((millis() - start) < timeout_ms) {
    time(&now);
    if (now > 1700000000) {
      return true;
    }
    delay(300);
  }
  return false;
}

void log_price(const PriceResult& result) {
  if (!result.ok) {
    Serial.printf("[price] error: %s\n", result.error.c_str());
    return;
  }
  Serial.printf("[price] %s-%s: %.2f\n", PRICE_SYMBOL, PRICE_CURRENCY, result.price);
}
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(200);

  display_init();
  display_status("WiFi", "Connecting...");

  if (connect_wifi(20000)) {
    log_wifi_info();
    display_status("WiFi", "Connected");

    if (sync_time(10000)) {
      Serial.println("Time synced via NTP.");
    } else {
      Serial.println("Time sync failed.");
    }
  } else {
    Serial.println("WiFi connection failed.");
    log_wifi_info();
    display_status("WiFi", "Failed");
  }
}

void loop() {
  const unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED && now - last_wifi_attempt_ms > 10000) {
    last_wifi_attempt_ms = now;
    display_status("WiFi", "Reconnecting");
    connect_wifi(15000);
    log_wifi_info();
  }

  if (now - last_update_ms >= PRICE_UPDATE_INTERVAL_MS) {
    last_update_ms = now;
    if (WiFi.status() == WL_CONNECTED) {
      PriceResult result = fetch_spot_price();
      log_price(result);

      if (result.ok) {
        display_price(result.price, result.currency);
      } else {
        display_status("Price", result.error);
      }
    } else {
      Serial.println("[price] skipped: WiFi disconnected");
      display_status("WiFi", "Disconnected");
    }
  }

  delay(50);
}
