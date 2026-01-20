#pragma once

#include <Arduino.h>
#include <TMCStepper.h>

#include "pins.h"
#include "config_defaults.h"
#include "Storage/Prefs.h"  // Settings, HomingData

struct HomeResult {
  bool ok = false;
  int32_t travelSteps = 0;
};

// Minimal motor wrapper for TMC2209 (STEP/DIR + UART config)
class Motor {
public:
  void begin(const Settings& s);

  // Active-LOW enable on most TMC modules
  void enable(bool on);

  void setDirection(bool forward);

  // Single STEP pulse (hi then low). Defaults are conservative.
  void stepPulse(uint16_t hiUs = 2, uint16_t loUs = 2);

  // Run stallguard homing to both ends using StallGuard.
  HomeResult homeBothEnds(uint8_t sgThrs = cfg::DEFAULT_SGTHRS,
                          uint16_t sgResultStall = cfg::DEFAULT_STALL_SG_RESULT);

  // Access underlying driver if needed
  TMC2209Stepper* driver() { return _driver; }

private:
  void applyStallConfig(uint8_t sgThrs);

  HardwareSerial _tmcSerial = HardwareSerial(cfg::TMC_UART_PORT);
  TMC2209Stepper* _driver = nullptr;

  uint16_t _microsteps = cfg::DEFAULT_MICROSTEPS;
  uint16_t _currentmA = cfg::DEFAULT_RMS_CURRENT_MA;
  bool _invertDir = false;
};
