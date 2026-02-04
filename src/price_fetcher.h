#pragma once

#include <Arduino.h>

struct PriceResult {
  bool ok = false;
  double price = 0.0;
  String currency;
  String error;
};

PriceResult fetch_spot_price();
String build_price_url();
