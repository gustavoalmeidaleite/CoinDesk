#include "price_fetcher.h"
#include "config.h"

#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

String build_price_url() {
  String url = "https://api.coinbase.com/v2/prices/";
  url += PRICE_SYMBOL;
  url += "-";
  url += PRICE_CURRENCY;
  url += "/spot";
  return url;
}

PriceResult fetch_spot_price() {
  PriceResult result;

  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(8000);

  HTTPClient http;
  const String url = build_price_url();
  if (!http.begin(client, url)) {
    result.error = "http.begin failed";
    return result;
  }

  http.addHeader("User-Agent", "HeltecESP32S3/1.0");
  http.setTimeout(8000);
  const int code = http.GET();
  if (code != HTTP_CODE_OK) {
    if (code < 0) {
      result.error = String("HTTP ") + http.errorToString(code);
    } else {
      result.error = String("HTTP ") + String(code);
    }
    http.end();
    return result;
  }

  StaticJsonDocument<512> doc;
  DeserializationError err = deserializeJson(doc, http.getStream());
  if (err) {
    result.error = String("JSON ") + err.c_str();
    http.end();
    return result;
  }

  const char* amount = doc["data"]["amount"];
  const char* currency = doc["data"]["currency"];
  if (!amount || !currency) {
    result.error = "JSON missing fields";
    http.end();
    return result;
  }

  result.price = atof(amount);
  result.currency = currency;
  result.ok = true;
  http.end();
  return result;
}
