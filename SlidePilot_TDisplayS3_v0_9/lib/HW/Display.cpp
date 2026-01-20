#include "Display.h"

void Display::begin() {
  pinMode((int)PIN_LCD_POWER_ON, OUTPUT);
  digitalWrite((int)PIN_LCD_POWER_ON, HIGH);

  _lcd.init();
  _lcd.setRotation(1);      // landscape (320x170)
  setBacklight(200);        // 0..255
  _lcd.fillScreen(TFT_BLACK);
}

void Display::setBacklight(uint8_t duty255) {
  _lcd.setBrightness(duty255);
}

LGFX& Display::gfx() {
  return _lcd;
}

