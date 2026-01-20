#pragma once

#include <Arduino.h>

// Central home for project defaults.
// Keep this file *boring* and stable: constants only.

namespace cfg {

  // Serial
  static constexpr uint32_t SERIAL_BAUD = 115200;

  // I2C (AS5600)
  static constexpr uint32_t I2C_FREQ_HZ = 400000;
  // Backwards-compat alias used in some modules
  static constexpr uint32_t I2C_FREQ = I2C_FREQ_HZ;

  // ----------------------------
  // TMC2209 (UART)
  // ----------------------------
  // Which UART peripheral to use for the driver. UART1 maps to Serial1.
  static constexpr int      TMC_UART_PORT = 1;
  static constexpr uint32_t TMC_UART_BAUD = 115200;
  static constexpr float    TMC_R_SENSE   = 0.11f;   // Common for many 2209 boards

  // Motion defaults
  static constexpr uint16_t DEFAULT_MICROSTEPS      = 256;
  static constexpr uint16_t DEFAULT_STEP_PULSE_US   = 4;      // HIGH pulse width for STEP (us)

  // Motor behavior
  static constexpr bool     DEFAULT_MOTOR_ENABLED     = true;
  static constexpr bool     DEFAULT_MOTOR_DIR_INVERT  = false;

  // Current (mA)
  // Note: TMCStepper uses RMS current.
  static constexpr uint16_t DEFAULT_RMS_CURRENT_MA  = 800;
  static constexpr uint16_t DEFAULT_RUN_CURRENT_MA  = DEFAULT_RMS_CURRENT_MA;
  static constexpr uint16_t DEFAULT_STALL_CURRENT_MA = 900;

  // Driver features
  static constexpr bool     DEFAULT_STEALTHCHOP     = true;
  static constexpr float    DEFAULT_HOLD_MULTIPLIER = 0.50f;  // hold current = run * multiplier

  // StallGuard tuning (placeholders; tweak later)
  static constexpr uint8_t  DEFAULT_SGTHRS          = 70;     // 0..255

  // Some code paths referenced two historical names; keep both.
  static constexpr int32_t  DEFAULT_SG_RESULT_STALL = 50;
  static constexpr int32_t  DEFAULT_STALL_SG_RESULT = DEFAULT_SG_RESULT_STALL;

  // Homing defaults (used by homeBothEnds). These are conservative.
  static constexpr uint32_t DEFAULT_HOME_STEP_DELAY_US    = 1200;
  static constexpr int32_t  DEFAULT_HOME_MAX_STEPS        = 200000;
  static constexpr int32_t  DEFAULT_HOME_BACKOFF_STEPS    = 800;
  static constexpr uint16_t DEFAULT_STALL_COUNT           = 6;

}
