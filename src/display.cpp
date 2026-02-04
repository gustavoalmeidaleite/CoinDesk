#include "display.h"
#include "config.h"

#include <Wire.h>
#include <U8g2lib.h>

#if USE_OLED
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, OLED_RST);
#endif

static void enable_vext() {
#if ENABLE_VEXT_CTRL
  pinMode(PIN_VEXT_CTRL, OUTPUT);
  digitalWrite(PIN_VEXT_CTRL, LOW);
#endif
}

void display_init() {
#if USE_OLED
  enable_vext();
  Wire.begin(OLED_SDA, OLED_SCL);
  u8g2.begin();
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.clearBuffer();
  u8g2.drawStr(0, 12, "Booting...");
  u8g2.sendBuffer();
#endif
}

void display_status(const String& line1, const String& line2) {
#if USE_OLED
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawStr(0, 12, line1.c_str());
  u8g2.drawStr(0, 28, line2.c_str());
  u8g2.sendBuffer();
#else
  (void)line1;
  (void)line2;
#endif
}

void display_price(double price, const String& currency) {
#if USE_OLED
  char value[24];
  snprintf(value, sizeof(value), "%.2f", price);

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawStr(0, 12, "BTC Spot");

  u8g2.setFont(u8g2_font_fub20_tf);
  u8g2.drawStr(0, 46, value);

  u8g2.setFont(u8g2_font_6x12_tf);
  u8g2.drawStr(0, 62, currency.c_str());
  u8g2.sendBuffer();
#else
  (void)price;
  (void)currency;
#endif
}
