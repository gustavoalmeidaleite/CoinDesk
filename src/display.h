#pragma once

#include <Arduino.h>

void display_init();
void display_status(const String& line1, const String& line2);
void display_price(double price, const String& currency);
