#pragma once
#include <Arduino.h>

enum class Screen : uint8_t { BOOT, MAIN, SETTINGS, BLE_DEBUG, MARKERS, MARKER_EDIT, SET_POS, RECORD_TIME, WIZARD, TEST, RUN, POPUP };
enum class Mode   : uint8_t { SINGLE, BOUNCE, TIMELAPSE };
enum class Wizard : uint8_t { NONE, MECH_CAL, ENDPOINTS, TMC_CURRENT, BMPCC_PAIR, BMPCC_TIMELAPSE };

enum class Ease : uint8_t { NONE=0, IN=1, OUT=2, BOTH=3 };

struct Marker {
  bool set = false;
  float posPct = 0.0f;
  Ease ease = Ease::NONE;
  bool pause = false;
  uint16_t pauseSec = 0;
};

struct UIState {
  Screen screen = Screen::BOOT;
  Mode mode = Mode::SINGLE;

  int mainSel = 0;
  int settingsSel = 0;

  static constexpr int MAX_MARKERS = 6;
  Marker markers[MAX_MARKERS];
  int markerCount = 2;

  int markerSel = 0;
  int markerMenuSel = 0;

  int markerEditSel = 0;

  int activeMarker = 0;
  float livePosPct = 0.0f;
  int32_t liveTicks = 0;

  bool editing = false;
  bool editPost = false;
  int tcField = 0;
  int recordSel = 0;

  Wizard wizard = Wizard::NONE;
  int wizardStep = 0;

  float mechTargetMm = 10.0f;
  int32_t mechStepsMoved = 0;

  int32_t tempLeftTicks = 0;
  int32_t tempRightTicks = 0;

  uint16_t tempCurrentmA = 600;

  bool running = false;
  float runProgress = 0.0f;
  uint8_t runPhase = 1; // 0=PRE 1=MOVE 2=POST
  uint32_t runPhaseMsLeft = 0;
  bool runRecording = false;

  // ===== Testing screen =====
  bool testAuto = false;
  int8_t testDir = 1; // +1 / -1
  uint32_t testStepDelayUs = 900; // slower = larger
  uint8_t testSpeedSel = 1; // 0..2

  int popupSel = 0;

  // ===== BLE debug =====
  bool bleDbgEnabled=false;
  uint32_t bleDbgPackets=0;
  char bleDbgTag[8] = {0};
  uint8_t bleDbgLast[20] = {0};
};
