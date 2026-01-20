#include "BMPCC.h"

#include <Arduino.h>
#include <BlueMagic32.h>
#include <cstring>

static void printHexLine(const char* tag, const uint8_t* data, size_t len){
  Serial.printf("[%lu] %s ", (unsigned long)millis(), tag);
  for (size_t i=0;i<len;i++){
    Serial.printf("%02X", data[i]);
    if (i+1<len) Serial.print(' ');
  }
  Serial.println();
}

// ---- Custom packets (EXPERIMENTAL) ----
// BlueMagic32 supports custom(data,len).
// We don't yet have verified bytes for "enable timelapse mode" on the BMPCC4K,
// so these lengths default to 0 (no-op).
static const uint8_t TL_ENABLE_PKT[]  = { 0x00 };
static const uint8_t TL_DISABLE_PKT[] = { 0x00 };
static const size_t TL_ENABLE_LEN  = 0;
static const size_t TL_DISABLE_LEN = 0;

void BMPCC::connectTask(void* param){
  BMPCC* self = reinterpret_cast<BMPCC*>(param);

  BMDConnection.begin(self->_bleName.c_str());
  BMDControl = BMDConnection.connect();

  self->_connecting = false;
  self->_connected = BMDConnection.available();

  vTaskDelete(nullptr);
}

void BMPCC::begin(){
  _connected = false;
  _connecting = false;
  _dbgPackets = 0;
  memset((void*)_dbgLast, 0, sizeof(_dbgLast));
  memset((void*)_dbgTag, 0, sizeof(_dbgTag));
}

void BMPCC::setDebugLogging(bool on){
  if (!_settings) return;
  _settings->bleDebugLog = on;
}

void BMPCC::clearDebugLog(){
  _dbgPackets = 0;
  memset((void*)_dbgLast, 0, sizeof(_dbgLast));
  memset((void*)_dbgTag, 0, sizeof(_dbgTag));
}

BleDebugSnapshot BMPCC::debugSnapshot() const{
  BleDebugSnapshot s;
  if (_settings) s.enabled = _settings->bleDebugLog;
  s.packets = _dbgPackets;
  memcpy((void*)s.data, (const void*)_dbgLast, sizeof(_dbgLast));
  memcpy((void*)s.tag, (const void*)_dbgTag, sizeof(_dbgTag));
  return s;
}

void BMPCC::tick(){
  _connected = BMDConnection.available();
  if (!_connected) return;
  if (!_settings) return;
  if (!_settings->bleDebugLog) return;
  if (BMDControl == nullptr) return;

  const size_t N = 20;

  if (BMDControl->settingsChanged()){
    const uint8_t* d = (const uint8_t*)BMDControl->settingsData();
    if (d){
      memcpy((void*)_dbgLast, d, N);
      strncpy((char*)_dbgTag, "SET", sizeof(_dbgTag)-1);
      _dbgPackets++;
      printHexLine("BMPCC SET", d, N);
    }
  }
  if (BMDControl->statusChanged()){
    const uint8_t* d = (const uint8_t*)BMDControl->statusData();
    if (d){
      memcpy((void*)_dbgLast, d, N);
      strncpy((char*)_dbgTag, "STA", sizeof(_dbgTag)-1);
      _dbgPackets++;
      printHexLine("BMPCC STA", d, N);
    }
  }
  if (BMDControl->timecodeChanged()){
    const uint8_t* d = (const uint8_t*)BMDControl->timecodeData();
    if (d){
      memcpy((void*)_dbgLast, d, N);
      strncpy((char*)_dbgTag, "TC", sizeof(_dbgTag)-1);
      _dbgPackets++;
      printHexLine("BMPCC TC ", d, N);
    }
  }

  // NOTE: BlueMagic32 does NOT expose getters like recording(), iso(), etc.
  // Keep this safe until we implement parsing ourselves.
  if (BMDControl->changed()){
    Serial.println("[BMPCC] changed");
  }
}

void BMPCC::startPairing(const char* bleDeviceName){
  if (_connecting) return;
  _bleName = bleDeviceName ? bleDeviceName : "SlidePilot";

  _connecting = true;
  _connected = false;

  xTaskCreatePinnedToCore(
    BMPCC::connectTask,
    "bmpcc_ble",
    8192,
    this,
    1,
    nullptr,
    0
  );
}

void BMPCC::startRecord(){
  if (!BMDConnection.available() || BMDControl == nullptr) return;
  BMDControl->record(true);
}

void BMPCC::stopRecord(){
  if (!BMDConnection.available() || BMDControl == nullptr) return;
  BMDControl->record(false);
}

void BMPCC::setTimelapseFlag(bool on){
  if (!_settings) return;
  if (!_settings->bleToggleTimelapseFlag) return;
  if (!BMDConnection.available() || BMDControl == nullptr) return;

  if (on){
    if (TL_ENABLE_LEN) BMDControl->custom((uint8_t*)TL_ENABLE_PKT, TL_ENABLE_LEN);
  } else {
    if (TL_DISABLE_LEN) BMDControl->custom((uint8_t*)TL_DISABLE_PKT, TL_DISABLE_LEN);
  }
}