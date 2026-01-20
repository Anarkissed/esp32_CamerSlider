#include "Input.h"

volatile int32_t Input::_encTicks = 0;
volatile uint8_t Input::_encState = 0;

static inline uint8_t readAB(){
  return (digitalRead((int)PIN_ENC_A) ? 1 : 0) | (digitalRead((int)PIN_ENC_B) ? 2 : 0);
}

void IRAM_ATTR Input::isrEnc(){
  static const int8_t table[16] = {
    0, -1,  1, 0,
    1,  0,  0, -1,
   -1,  0,  0, 1,
    0,  1, -1, 0
  };

  uint8_t ab = readAB();
  uint8_t idx = ((_encState & 0x03) << 2) | (ab & 0x03);
  _encState = ab;
  _encTicks += table[idx];
}

void Input::begin(){
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  pinMode(PIN_ENC_SW, INPUT_PULLUP);

  pinMode(PIN_BTN_BOOT, INPUT_PULLUP);
  pinMode(PIN_BTN_IO14, INPUT_PULLUP);

  _encState = readAB();
  _encTicks = 0;

  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), Input::isrEnc, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), Input::isrEnc, CHANGE);
}

InputFrame Input::poll(){
  InputFrame f;

  int32_t ticks;
  noInterrupts();
  ticks = _encTicks;
  _encTicks = 0;
  interrupts();

  f.encDetents = ticks / 4;

  f.encPressed = (digitalRead(PIN_ENC_SW) == LOW);
  f.btnBootPressed = (digitalRead(PIN_BTN_BOOT) == LOW);
  f.btnIO14Pressed = (digitalRead(PIN_BTN_IO14) == LOW);

  return f;
}