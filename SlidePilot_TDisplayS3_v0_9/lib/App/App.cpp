#include "App.h"

#include "config_defaults.h"
#include "pins.h"

static int clampi(int v, int lo, int hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

void App::begin() {
  Serial.begin(cfg::SERIAL_BAUD);
  delay(150);
  Serial.println("\n[SlidePilot] boot");

  _prefs.begin();
  _prefs.load(_settings, _home);

  _input.begin();
  _as5600.begin(PIN_I2C_SDA, PIN_I2C_SCL, cfg::I2C_FREQ);

  _display.begin();
  _renderer.begin(&_display.gfx());

  _motor.begin(_settings);
  _motor.enable(true);

  _bmpcc.begin();

  _ui.screen = Screen::MAIN;
  _ui.header = "SlidePilot";
  _ui.hint = "Enc: move  Click: select  A: back";
  _ui.mode = Mode::SINGLE;
  _ui.mainSel = 0;
  _ui.settingsSel = 0;
  _ui.wizardSel = 0;
  _ui.setposSel = 0;
  _ui.runningText = "";
  _ui.runningPercent = 0;
  _ui.bleLogText = "";
  _ui.timecodeText = "00:00:00:00";
  _ui.testingHint = "";

  _lastRenderMs = 0;
  _running = false;
}

void App::tick() {
  const uint32_t now = millis();

  const InputFrame in = _input.read();
  handleInput(in);

  // Keep a simple live debug line (shown on TEST screen in the UI renderer)
  static uint32_t lastSampleMs = 0;
  if (now - lastSampleMs >= 250) {
    const int32_t asTicks = _as5600.readMultiTurnTicks();
    char buf[96];
    snprintf(buf, sizeof(buf), "EncDet=%d  EncTicks=%ld  AS5600=%ld", in.encDetents, (long)_input.encoderTicks(), (long)asTicks);
    _ui.testingHint = String(buf);
    lastSampleMs = now;
  }

  if (_running) {
    tickTestJog();
  }

  _bmpcc.tick();

  // Render at ~30 FPS
  if (now - _lastRenderMs >= 33) {
    _renderer.draw(_ui, _settings, _home);
    _lastRenderMs = now;
  }
}

void App::handleInput(const InputFrame& in) {
  switch (_ui.screen) {
    case Screen::MAIN:
      handleMain(in);
      break;

    case Screen::SETTINGS:
      handleSettings(in);
      break;

    case Screen::BLE_DEBUG:
      if (in.btnIO14Pressed) {
        goMain();
      }
      break;

    case Screen::RUNNING:
      // Encoder click cancels the test-jog in testing mode
      if (_settings.testingMode && in.encPressed) {
        _running = false;
        goMain();
      }
      if (in.btnIO14Pressed) {
        // Back always returns to main
        _running = false;
        goMain();
      }
      break;

    case Screen::TEST:
      if (in.btnIO14Pressed) {
        goMain();
      }
      break;

    default:
      if (in.btnIO14Pressed) {
        goMain();
      }
      break;
  }
}

void App::handleMain(const InputFrame& in) {
  if (in.encDetents != 0) {
    _ui.mainSel = clampi(_ui.mainSel + (in.encDetents > 0 ? 1 : -1), 0, 2);
  }

  if (in.encPressed) {
    if (_ui.mainSel == 0) {
      // Cycle mode
      _ui.mode = static_cast<Mode>((static_cast<int>(_ui.mode) + 1) % 4);
    } else if (_ui.mainSel == 1) {
      // Settings
      _ui.screen = Screen::SETTINGS;
      _ui.header = "Settings";
      _ui.hint = "Enc: move  Click: toggle/select  A: back";
    } else if (_ui.mainSel == 2) {
      // Start
      if (_settings.testingMode) {
        startTestJog();
      } else {
        _ui.screen = Screen::RUNNING;
        _ui.header = "Homing";
        _ui.runningText = "Homing...";
        _ui.runningPercent = 0;

        const HomeResult r = _motor.homeBothEnds(cfg::DEFAULT_SGTHRS, cfg::DEFAULT_SG_RESULT_STALL);
        _home.isHomed = r.ok;
        _home.travelSteps = r.travelSteps;
        _home.lastHomeEpoch = (uint32_t)(millis() / 1000);
        _prefs.save(_settings, _home);

        goMain();
      }
    }
  }

  // Quick toggle for testing mode using BOOT button
  if (in.btnBootPressed) {
    _settings.testingMode = !_settings.testingMode;
    saveSettings();
    _ui.hint = _settings.testingMode ? "Testing Mode ON (BOOT toggles)" : "Testing Mode OFF";
  }
}

void App::handleSettings(const InputFrame& in) {
  constexpr int kMaxIndex = 10; // matches renderer list length

  if (in.encDetents != 0) {
    _ui.settingsSel = clampi(_ui.settingsSel + (in.encDetents > 0 ? 1 : -1), 0, kMaxIndex);
  }

  if (in.btnIO14Pressed) {
    goMain();
    return;
  }

  if (!in.encPressed) return;

  switch (_ui.settingsSel) {
    case 0: // Invert Dir
      _settings.invertDir = !_settings.invertDir;
      saveSettings();
      _motor.begin(_settings);
      break;

    case 7: // BLE Debug Log
      _settings.bleDebugLog = !_settings.bleDebugLog;
      saveSettings();
      _ui.screen = Screen::BLE_DEBUG;
      _ui.header = "BLE Debug";
      _ui.hint = "A: back";
      break;

    case 8: // Testing Mode
      _settings.testingMode = !_settings.testingMode;
      saveSettings();
      break;

    case 9: // Re-Home slider
      if (_settings.testingMode) {
        _ui.screen = Screen::TEST;
        _ui.header = "Testing";
        _ui.hint = "Testing mode: homing disabled. A: back";
      } else {
        _ui.screen = Screen::RUNNING;
        _ui.header = "Homing";
        _ui.runningText = "Homing...";
        _ui.runningPercent = 0;

        const HomeResult r = _motor.homeBothEnds(cfg::DEFAULT_SGTHRS, cfg::DEFAULT_SG_RESULT_STALL);
        _home.isHomed = r.ok;
        _home.travelSteps = r.travelSteps;
        _home.lastHomeEpoch = (uint32_t)(millis() / 1000);
        _prefs.save(_settings, _home);

        goMain();
      }
      break;

    case 10: // Back
      goMain();
      break;

    default:
      // Other settings are not implemented yet in firmware; renderer still shows them.
      break;
  }
}

void App::startTestJog() {
  _ui.screen = Screen::RUNNING;
  _ui.header = "Test Jog";
  _ui.runningText = "Jogging (Testing Mode)";
  _ui.runningPercent = 0;

  _running = true;
  _runForward = true;
  _runTotalSteps = 4000;
  _runDoneSteps = 0;

  _motor.setDirection(_runForward);
}

void App::tickTestJog() {
  if (!_running) return;

  // Run a chunk of steps per tick so the movement is visible without blocking UI
  constexpr int kStepsPerTick = 30;
  for (int i = 0; i < kStepsPerTick; i++) {
    _motor.stepPulse(cfg::DEFAULT_STEP_PULSE_US, cfg::DEFAULT_STEP_PULSE_US);
    _runDoneSteps++;

    if (_runDoneSteps >= _runTotalSteps) {
      _running = false;
      goMain();
      return;
    }
  }

  _ui.runningPercent = (uint8_t)((_runDoneSteps * 100) / _runTotalSteps);
}

void App::goMain() {
  _ui.screen = Screen::MAIN;
  _ui.header = "SlidePilot";
  _ui.hint = _settings.testingMode ? "Testing Mode ON" : "Enc: move  Click: select  A: back";
  _ui.mainSel = clampi(_ui.mainSel, 0, 2);
}

void App::saveSettings() {
  _prefs.save(_settings, _home);
}
