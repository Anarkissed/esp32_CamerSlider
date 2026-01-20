#include "Motor.h"

void Motor::begin(const Settings& s) {
  pinMode((int)PIN_TMC_STEP, OUTPUT);
  pinMode((int)PIN_TMC_DIR, OUTPUT);
  pinMode((int)PIN_TMC_EN, OUTPUT);
  digitalWrite((int)PIN_TMC_EN, HIGH);

  _tmcSerial.begin(cfg::TMC_UART_BAUD, SERIAL_8N1, (int)PIN_TMC_UART_RX, (int)PIN_TMC_UART_TX);

  static TMC2209Stepper driver(&_tmcSerial, cfg::TMC_R_SENSE, 0b00);
  _driver = &driver;

  _rmsCurrent = s.rmsCurrentmA;

  _driver->begin();
  _driver->toff(5);
  _driver->blank_time(24);
  _driver->microsteps(_microsteps); // set to highest microstep by default
  _driver->rms_current(_rmsCurrent);

  _driver->en_spreadCycle(false);
  _driver->pwm_autoscale(true);

  enable(true);
  applyStallConfig(s.sgthrs);
}

void Motor::enable(bool on) {
  digitalWrite((int)PIN_TMC_EN, on ? LOW : HIGH);
}

void Motor::setDirection(bool forward) {
  digitalWrite((int)PIN_TMC_DIR, forward ? HIGH : LOW);
}

void Motor::stepPulse(uint16_t usHigh, uint16_t usLow) {
  digitalWrite((int)PIN_TMC_STEP, HIGH);
  delayMicroseconds(usHigh);
  digitalWrite((int)PIN_TMC_STEP, LOW);
  delayMicroseconds(usLow);
}

void Motor::setMicrosteps(uint16_t ms) {
  _microsteps = ms;
  if (_driver) _driver->microsteps(ms);
}

void Motor::setRMSCurrent(uint16_t mA) {
  _rmsCurrent = mA;
  if (_driver) _driver->rms_current(mA);
}

void Motor::jogSteps(int32_t steps, uint32_t stepDelayUs) {
  if (steps == 0) return;
  bool fwd = steps > 0;
  setDirection(fwd);
  int32_t n = steps > 0 ? steps : -steps;
  enable(true);
  for (int32_t i=0;i<n;i++){
    stepPulse(3,3);
    if (stepDelayUs > 6) delayMicroseconds(stepDelayUs - 6);
  }
}

void Motor::applyStallConfig(uint8_t sgthrs) {
  if (!_driver) return;
  _driver->en_spreadCycle(true);
  _driver->TCOOLTHRS(0xFFFFF);
  _driver->SGTHRS(sgthrs);
}

HomeResult Motor::homeBothEnds(uint8_t sgthrs, uint16_t sgResultStall) {
  HomeResult r;
  if (!_driver) return r;

  applyStallConfig(sgthrs);
  enable(true);

  const uint32_t delayUs = cfg::DEFAULT_HOME_STEP_DELAY_US;
  const int32_t maxSteps = cfg::DEFAULT_HOME_MAX_STEPS;
  const int32_t backoff  = cfg::DEFAULT_HOME_BACKOFF_STEPS;
  const uint16_t stallCount = cfg::DEFAULT_STALL_COUNT;

  auto stepWait = [&](){ if (delayUs > 6) delayMicroseconds(delayUs-6); };

  auto moveUntilStall = [&](bool dir)->int32_t{
    setDirection(dir);
    int32_t steps=0;
    uint16_t stallConsec=0;
    while (steps < maxSteps){
      stepPulse(3,3); steps++; stepWait();
      if ((steps % 80)==0){
        uint16_t sg = _driver->SG_RESULT();
        if (sg < sgResultStall) stallConsec++; else stallConsec=0;
        if (stallConsec >= stallCount) break;
      }
    }
    if (steps >= maxSteps) return -1;
    return steps;
  };

  if (moveUntilStall(false) < 0) return r;
  setDirection(true);
  for (int32_t i=0;i<backoff;i++){ stepPulse(3,3); stepWait(); }

  int32_t travel = moveUntilStall(true);
  if (travel < 0) return r;

  setDirection(false);
  for (int32_t i=0;i<backoff;i++){ stepPulse(3,3); stepWait(); }

  r.ok = true;
  r.travelSteps = travel;
  return r;
}
