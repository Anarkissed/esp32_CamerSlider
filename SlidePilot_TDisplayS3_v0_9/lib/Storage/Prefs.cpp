#include "Prefs.h"
#include <Preferences.h>

static Preferences prefs;

static uint32_t tcToU32(const Timecode& t){
  return (uint32_t)t.h<<24 | (uint32_t)t.m<<16 | (uint32_t)t.s<<8 | (uint32_t)t.f;
}
static Timecode u32ToTc(uint32_t v){
  Timecode t;
  t.h = (v>>24)&0xFF;
  t.m = (v>>16)&0xFF;
  t.s = (v>>8)&0xFF;
  t.f = (v)&0xFF;
  return t;
}

void Prefs::load(Settings& s, HomingData& h) {
  prefs.begin("slidepilot", false);

  s.stepsPerMm = prefs.getFloat("stepsPerMm", s.stepsPerMm);

  s.testingMode = prefs.getBool("testMode", s.testingMode);

  s.fps = prefs.getUChar("fps", s.fps);
  s.preroll = u32ToTc(prefs.getUInt("preTC", tcToU32(s.preroll)));
  s.postroll = u32ToTc(prefs.getUInt("postTC", tcToU32(s.postroll)));
  s.differentPostroll = prefs.getBool("diffPost", s.differentPostroll);

  s.bleToggleTimelapseFlag = prefs.getBool("bleTL", s.bleToggleTimelapseFlag);
  s.bleDebugLog = prefs.getBool("bleDbg", false);

  s.bmpccTimelapseIntervalMs = prefs.getUShort("tlInt", s.bmpccTimelapseIntervalMs);

  s.sgthrs = prefs.getUChar("sgthrs", s.sgthrs);
  s.sgResultStall = prefs.getUShort("sgstall", s.sgResultStall);

  s.rmsCurrentmA = prefs.getUShort("rmsmA", s.rmsCurrentmA);

  h.valid = prefs.getBool("h_valid", h.valid);
  h.totalTravelSteps = prefs.getInt("h_steps", h.totalTravelSteps);
  h.leftTicks  = prefs.getInt("h_ltick", h.leftTicks);
  h.rightTicks = prefs.getInt("h_rtick", h.rightTicks);

  prefs.end();
}

void Prefs::save(const Settings& s, const HomingData& h) {
  prefs.begin("slidepilot", false);

  prefs.putFloat("stepsPerMm", s.stepsPerMm);

  prefs.putBool("testMode", s.testingMode);

  prefs.putUChar("fps", s.fps);
  prefs.putUInt("preTC", tcToU32(s.preroll));
  prefs.putUInt("postTC", tcToU32(s.postroll));
  prefs.putBool("diffPost", s.differentPostroll);

  prefs.putBool("bleTL", s.bleToggleTimelapseFlag);
  prefs.putBool("bleDbg", s.bleDebugLog);

  prefs.putUShort("tlInt", s.bmpccTimelapseIntervalMs);

  prefs.putUChar("sgthrs", s.sgthrs);
  prefs.putUShort("sgstall", s.sgResultStall);

  prefs.putUShort("rmsmA", s.rmsCurrentmA);

  prefs.putBool("h_valid", h.valid);
  prefs.putInt("h_steps", h.totalTravelSteps);
  prefs.putInt("h_ltick", h.leftTicks);
  prefs.putInt("h_rtick", h.rightTicks);

  prefs.end();
}
