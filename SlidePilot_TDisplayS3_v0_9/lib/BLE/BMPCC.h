#pragma once
#include <Arduino.h>
#include "Storage/Prefs.h"

/**
 * Thin wrapper around BlueMagic32 to keep the rest of the app library-agnostic.
 * Connection is kicked off from the Settings wizard (non-blocking via a task).
 *
 * Notes:
 * - First bond requires entering the camera passcode via Serial Monitor (per BlueMagic32 README).
 * - Once bonded, the camera + ESP32 should auto-reconnect on future boots.
 */
struct BleDebugSnapshot {
  bool enabled=false;
  uint32_t packets=0;
  char tag[8] = {0};
  uint8_t data[20] = {0};
};

class BMPCC {
public:
  void begin();
  void tick();

  void setDebugLogging(bool on);
  void clearDebugLog();
  BleDebugSnapshot debugSnapshot() const;
  void setSettings(Settings* s) { _settings=s; }

  bool isConnected() const { return _connected; }
  bool isConnecting() const { return _connecting; }

  // Start BLE connection/bonding workflow (runs in a background task).
  void startPairing(const char* bleDeviceName = "SlidePilot");

  // Camera actions (safe no-ops if not connected).
  void startRecord();
  void stopRecord();

  /**
   * Experimental: attempt to toggle the camera's time-lapse mode flag.
   * Implementation uses BlueMagic32 custom() command.
   * By default this function is a no-op unless Settings::bleToggleTimelapseFlag is true.
   *
   * If you later discover correct packet bytes, update the arrays in BMPCC.cpp.
   */
  void setTimelapseFlag(bool on);

private:
  static void connectTask(void* param);

  Settings* _settings=nullptr;
  volatile bool _connected=false;
  volatile bool _connecting=false;
  String _bleName = "SlidePilot";

  // ===== Debug logging =====
  volatile uint32_t _dbgPackets = 0;
  char _dbgTag[8] = {0};
  uint8_t _dbgLast[20] = {0};
};
