#pragma once
#include <Arduino.h>

// -----------------------------------------------------------------------------
// LilyGO T-Display S3 (typical pins)
// NOTE: If your board variant differs, only change the numbers here.
// -----------------------------------------------------------------------------

// --- LCD (ST7789) ---
static constexpr int PIN_LCD_SCK       = 18;
static constexpr int PIN_LCD_MOSI      = 17;
static constexpr int PIN_LCD_DC        = 16;
static constexpr int PIN_LCD_RST       = 21;
static constexpr int PIN_LCD_CS        = 15;
static constexpr int PIN_LCD_BL        = 38;   // backlight PWM pin (common on T-Display S3)
static constexpr int PIN_LCD_POWER_ON  = 15;   // some variants use a power-enable; ok to reuse if needed

// --- Buttons / Inputs ---
static constexpr int PIN_BTN_BOOT      = 0;    // BOOT button
static constexpr int PIN_BTN_IO14      = 14;   // “A/Back” button (your project uses IO14)

// --- Rotary Encoder (adjust to your wiring) ---
static constexpr int PIN_ENC_A         = 1;    // encoder A
static constexpr int PIN_ENC_B         = 2;    // encoder B
static constexpr int PIN_ENC_SW        = 3;    // encoder push switch

// --- I2C (AS5600) ---
static constexpr int PIN_I2C_SDA       = 43;
static constexpr int PIN_I2C_SCL       = 44;

// --- TMC2209 / Stepper (adjust to your wiring) ---
static constexpr int PIN_TMC_STEP      = 10;
static constexpr int PIN_TMC_DIR       = 11;
static constexpr int PIN_TMC_EN        = 12;
static constexpr int PIN_TMC_UART_RX   = 13;
static constexpr int PIN_TMC_UART_TX   = 9;