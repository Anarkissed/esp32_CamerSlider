#pragma once
#include <Arduino.h>

// Project pin map
#include "pins.h"

struct InputFrame {
  int32_t encDetents = 0;
  bool encPressed = false;
  bool btnBootPressed = false;
  bool btnIO14Pressed = false;
};

class Input {
public:
  void begin();
  InputFrame poll();
  inline InputFrame read() { return poll(); }

private:
  static void IRAM_ATTR isrEnc();
  static volatile int32_t _encTicks;
  static volatile uint8_t _encState;
};