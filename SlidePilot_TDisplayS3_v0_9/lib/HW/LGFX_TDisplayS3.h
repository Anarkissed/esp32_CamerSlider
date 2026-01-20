#pragma once

#include <LovyanGFX.hpp>

// LilyGO T-Display ESP32-S3 (1.9" ST7789 170x320) — 8-bit parallel
// Common pinout:
// BL=38, D0=39, D1=40, D2=41, D3=42, D4=45, D5=46, D6=47, D7=48
// WR=8, RD=9, DC=7, CS=6, RST=5, POWER_ON=15

class LGFX : public lgfx::LGFX_Device {
public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.freq_write = 40000000;
      cfg.freq_read  = 16000000;

      cfg.pin_wr = 8;
      cfg.pin_rd = 9;
      cfg.pin_rs = 7; // DC

      cfg.pin_d0 = 39;
      cfg.pin_d1 = 40;
      cfg.pin_d2 = 41;
      cfg.pin_d3 = 42;
      cfg.pin_d4 = 45;
      cfg.pin_d5 = 46;
      cfg.pin_d6 = 47;
      cfg.pin_d7 = 48;

      // LovyanGFX v1.2.7 uses `port` (not i2s_port). 0 selects LCD/I2S peripheral 0.
      cfg.port = 0;

      _bus.config(cfg);
      _panel.setBus(&_bus);
    }

    {
      auto pcfg = _panel.config();
      pcfg.pin_cs   = 6;
      pcfg.pin_rst  = 5;
      pcfg.pin_busy = -1;

      pcfg.panel_width  = 170;
      pcfg.panel_height = 320;

      // Common offsets for this board (matches many reference configs)
      pcfg.offset_x = 35;
      pcfg.offset_y = 0;
      pcfg.offset_rotation = 0;

      pcfg.readable = false;
      pcfg.invert   = true;
      pcfg.rgb_order = false;
      pcfg.dlen_16bit = false;
      pcfg.bus_shared = false;

      _panel.config(pcfg);
    }

    {
      auto lcfg = _light.config();
      lcfg.pin_bl = 38;
      lcfg.invert = false;
      lcfg.freq   = 12000;
      lcfg.pwm_channel = 7;
      _light.config(lcfg);
      _panel.setLight(&_light);
    }

    setPanel(&_panel);
  }

private:
  lgfx::Bus_Parallel8 _bus;
  lgfx::Panel_ST7789  _panel;
  lgfx::Light_PWM     _light;
};