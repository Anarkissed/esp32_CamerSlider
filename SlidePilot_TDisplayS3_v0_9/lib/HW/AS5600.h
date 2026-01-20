#pragma once
#include <Arduino.h>

// Guard Wire so builds don't hard-fail if someone's PlatformIO install is broken.
#if __has_include(<Wire.h>)
  #include <Wire.h>
  #define SLIDEPILOT_HAVE_WIRE 1
#else
  #define SLIDEPILOT_HAVE_WIRE 0
#endif

class AS5600 {
public:
  bool begin(int sda, int scl, uint32_t freq = 400000) {
    _sda = sda; _scl = scl;

#if !SLIDEPILOT_HAVE_WIRE
    _ok = false;
    _warned = false;
    return false;
#else
    Wire.begin(_sda, _scl, freq);
    delay(10);

    Wire.beginTransmission(0x36);
    if (Wire.endTransmission() != 0) {
      _ok = false;
      return false;
    }

    _ok = true;
    _lastRaw = readRawAngle();
    _ticks = 0;
    return true;
#endif
  }

  bool ok() const { return _ok; }

  void maybeWarnNoWire() {
#if !SLIDEPILOT_HAVE_WIRE
    if (!_warned && Serial) {
      _warned = true;
      Serial.println("[AS5600] Wire.h not found. AS5600 disabled for this build.");
      Serial.println("[AS5600] Fix by reinstalling PlatformIO espressif32 Arduino framework.");
    }
#endif
  }

  uint16_t readRawAngle() {
#if !SLIDEPILOT_HAVE_WIRE
    return 0;
#else
    if (!_ok) return 0;
    uint16_t msb = readReg8_(0x0C);
    uint16_t lsb = readReg8_(0x0D);
    return ((msb << 8) | lsb) & 0x0FFF;
#endif
  }

  int32_t readMultiTurnTicks() {
#if !SLIDEPILOT_HAVE_WIRE
    return 0;
#else
    if (!_ok) return 0;
    uint16_t raw = readRawAngle();
    int32_t delta = (int32_t)raw - (int32_t)_lastRaw;
    if (delta > 2048)  delta -= 4096;
    if (delta < -2048) delta += 4096;
    _ticks += delta;
    _lastRaw = raw;
    return _ticks;
#endif
  }

private:
  bool _ok = false;
  bool _warned = false;
  int _sda = -1, _scl = -1;
  uint16_t _lastRaw = 0;
  int32_t _ticks = 0;

#if SLIDEPILOT_HAVE_WIRE
  uint8_t readReg8_(uint8_t reg) {
    Wire.beginTransmission(0x36);
    Wire.write(reg);
    if (Wire.endTransmission(false) != 0) return 0;
    Wire.requestFrom((uint8_t)0x36, (uint8_t)1);
    if (Wire.available() < 1) return 0;
    return (uint8_t)Wire.read();
  }
#endif
};