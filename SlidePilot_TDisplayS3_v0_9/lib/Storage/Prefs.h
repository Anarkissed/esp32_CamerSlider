#pragma once
#include <Arduino.h>

struct Timecode {
  uint8_t h=0,m=0,s=0,f=0;
};

struct Settings {
    bool testingMode = true; // default ON for bench testing (skips homing-on-boot) // disables homing-on-boot so you can bench test motor + encoder

  float stepsPerMm = 80.0f;

  uint8_t fps = 30;
  Timecode preroll;
  Timecode postroll;
  bool differentPostroll = false;

  bool bleToggleTimelapseFlag = true;
  bool bleDebugLog = false;

  // Used by the Timelapse wizard to wait for the first captured frame before motion.
  uint16_t bmpccTimelapseIntervalMs = 2000;

  uint8_t sgthrs = 90;
  uint16_t sgResultStall = 40;

  uint16_t rmsCurrentmA = 600;
};

struct HomingData {
  bool valid = false;
  int32_t totalTravelSteps = 0;
  int32_t leftTicks = 0;
  int32_t rightTicks = 0;
};

class Prefs {
public:
  void load(Settings& s, HomingData& h);
  void save(const Settings& s, const HomingData& h);
};
