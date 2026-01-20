#pragma once

#include <Arduino.h>

#include "pins.h"

// If LovyanGFX is present, use the real driver.
// Otherwise provide a tiny stub so the project can still compile.
#if __has_include(<LovyanGFX.hpp>)
  #include <LovyanGFX.hpp>
  #include "LGFX_TDisplayS3.h"   // local to lib/HW/
#else
  #ifndef TFT_BLACK
    #define TFT_BLACK 0x0000
  #endif

  class LGFX {
  public:
    void init() {}
    void setRotation(int) {}
    void setBrightness(uint8_t) {}
    void fillScreen(uint16_t) {}

    int32_t width() const { return 320; }
    int32_t height() const { return 170; }

    template <typename... Args> void startWrite(Args...) {}
    template <typename... Args> void endWrite(Args...) {}
    template <typename... Args> void setTextColor(Args...) {}
    template <typename... Args> void setTextDatum(Args...) {}
    template <typename... Args> void setFont(Args...) {}
    template <typename... Args> void setTextSize(Args...) {}
    template <typename... Args> void drawString(Args...) {}
    template <typename... Args> void drawRoundRect(Args...) {}
    template <typename... Args> void fillRoundRect(Args...) {}
    template <typename... Args> void drawRect(Args...) {}
    template <typename... Args> void fillRect(Args...) {}
    template <typename... Args> void drawLine(Args...) {}
    template <typename... Args> void drawCircle(Args...) {}
    template <typename... Args> void fillCircle(Args...) {}
    template <typename... Args> void drawTriangle(Args...) {}
    template <typename... Args> void fillTriangle(Args...) {}
    template <typename... Args> void pushImage(Args...) {}
  };
#endif

class Display {
public:
  void begin();
  void setBacklight(uint8_t duty255);
  LGFX& gfx();

private:
  LGFX _lcd;
};