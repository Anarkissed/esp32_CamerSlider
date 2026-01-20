#include "UIRenderer.h"
#include "HW/LGFX_TDisplayS3.h"

static const char* modeName(Mode m){
  switch(m){
    case Mode::SINGLE: return "Single";
    case Mode::BOUNCE: return "Bounce";
    case Mode::TIMELAPSE: return "Timelapse";
  }
  return "";
}

void UIRenderer::begin(LGFX* lcd){
  g=lcd;
  g->setTextSize(1);
  g->setTextDatum(textdatum_t::middle_left);
}

void UIRenderer::pill(int x,int y,int w,int h,const char* txt,bool selected,bool solid){
  uint32_t fill = solid ? C_SEL_FILL : C_SURFACE;
  uint32_t fill2 = selected ? (solid ? C_SEL_FILL : C_HI_FILL) : fill;
  uint32_t stroke = selected ? C_HI_STROKE : C_STROKE;

  g->fillRoundRect(x,y,w,h,ui.pillR,fill2);
  g->drawRoundRect(x,y,w,h,ui.pillR,stroke);
  g->setTextColor(C_TEXT, fill2);
  g->drawString(txt, x+14, y+h/2);
}

void UIRenderer::drawTopBar(const char* header, bool showRight, const char* rightTxt, bool rightSelected){
  pill(ui.pad, ui.pad, ui.headerPillW, ui.pillH, header, false, false);
  if (showRight){
    int x = ui.W - ui.pad - ui.actionPillW;
    pill(x, ui.pad, ui.actionPillW, ui.pillH, rightTxt, rightSelected, true);
  }
}

void UIRenderer::drawBottomBar(const char* leftTxt, bool showRight, const char* rightTxt, bool rightSelected){
  int y = ui.H - ui.pad - ui.pillH;
  pill(ui.pad, y, ui.footerPillW, ui.pillH, leftTxt, false, false);
  if (showRight){
    int x = ui.W - ui.pad - ui.footerPillW;
    pill(x, y, ui.footerPillW, ui.pillH, rightTxt, rightSelected, true);
  }
}

void UIRenderer::card(int& x,int& y,int& w,int& h){
  x=ui.pad;
  y=ui.pad + ui.pillH + ui.gap;
  w=ui.W - ui.pad*2;
  h=(bottomBarTop() - ui.gap) - y;
  g->fillRoundRect(x,y,w,h,ui.cardR, C_SURFACE);
}

void UIRenderer::fmtTC(char* out,size_t n,const Timecode& t) const {
  snprintf(out,n,"%02uh %02um %02us %02uf", t.h, t.m, t.s, t.f);
}

void UIRenderer::fmtMsToTC(char* out,size_t n,uint32_t ms,uint8_t fps) const {
  // Convert milliseconds to timecode fields with given fps (drop-frame not handled).
  uint64_t totalFrames = (uint64_t)ms * (uint64_t)fps / 1000ULL;
  uint32_t ff = (uint32_t)(totalFrames % fps);
  uint64_t totalSeconds = totalFrames / fps;
  uint32_t ss = (uint32_t)(totalSeconds % 60ULL);
  uint64_t totalMinutes = totalSeconds / 60ULL;
  uint32_t mm = (uint32_t)(totalMinutes % 60ULL);
  uint64_t hh = (totalMinutes / 60ULL) % 24ULL;
  snprintf(out, n, "%02lluh %02um %02us %02uf", (unsigned long long)hh, mm, ss, ff);
}


const char* UIRenderer::easeName(Ease e) const {
  switch(e){
    case Ease::NONE: return "None";
    case Ease::IN: return "Ease In";
    case Ease::OUT: return "Ease Out";
    case Ease::BOTH: return "In/Out";
  }
  return "None";
}

void UIRenderer::drawBoot(const UIState& s){
  drawTopBar("SlidePilot", false, "", false);
  int x,y,w,h; card(x,y,w,h);
  g->setTextColor(C_TEXT, C_SURFACE);
  g->setTextDatum(textdatum_t::middle_center);
  g->drawString("Booting...", ui.W/2, y+24);
  g->setTextDatum(textdatum_t::middle_left);
  g->setTextColor(C_MUTED, C_SURFACE);
  g->drawString("Homing + loading settings", x+18, y+56);
  (void)s;
}

void UIRenderer::drawMain(const UIState& s){
  drawTopBar(modeName(s.mode), true, "Settings", s.mainSel==1);
  int x,y,w,h; card(x,y,w,h);
  if (s.mainSel==0) g->drawRoundRect(x,y,w,h,ui.cardR, C_HI_STROKE);

  int railY = y + (int)(h*0.70f);
  int railX1 = x + 18;
  int railX2 = x + w - 18;
  g->drawLine(railX1, railY, railX2, railY, C_MUTED);

  for (int i=0;i<s.markerCount;i++){
    float pct = s.markers[i].set ? s.markers[i].posPct : (float)(i)* (100.0f/max(1,s.markerCount-1));
    int mx = railX1 + (int)((railX2-railX1)*(pct/100.0f));
    g->fillCircle(mx, railY, 6, s.markers[i].set ? C_HI_STROKE : C_STROKE);
  }

  drawBottomBar("Mode", true, "Start", s.mainSel==2);
}

void UIRenderer::drawSettings(const UIState& s, const Settings& cfg, const HomingData& home){
  drawTopBar("Settings", false, "", false);
  int x,y,w,h; card(x,y,w,h);

  const char* items[] = {
    "Mechanical Calibration",
    "Endpoint Wizard",
    "Record Times",
    "TMC Current Wizard",
    "BMPCC Bluetooth Wizard",
    "BMPCC Timelapse Wizard",
    "Toggle Timelapse Flag",
    "BLE Debug Log",
    "Testing Mode",
    "Re-Home Slider",
    "Back",
  };
  const int n = sizeof(items)/sizeof(items[0]);

  int yy = y + 18;
  for (int i=0;i<n;i++){
    bool sel = (s.settingsSel==i);
    if (sel){
      g->fillRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_FILL);
      g->drawRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_STROKE);
    }
    g->setTextColor(C_TEXT, C_SURFACE);
    g->drawString(items[i], x+18, yy);

    g->setTextDatum(textdatum_t::middle_right);
if (i==0){
  char b[20]; snprintf(b,sizeof(b),"%.2f", cfg.stepsPerMm);
  g->drawString(b, x+w-18, yy);
} else if (i==1){
  g->drawString(home.valid ? "OK" : "SET", x+w-18, yy);
} else if (i==5){
  g->drawString(cfg.bleToggleTimelapseFlag ? "ON" : "OFF", x+w-18, yy);
} else if (i==6){
  g->drawString(cfg.testingMode ? "ON" : "OFF", x+w-18, yy);
}
g->setTextDatum(textdatum_t::middle_left);

    yy += 22;
  }

  drawBottomBar("Back", true, "Select", false);
}

void UIRenderer::drawBleDebug(const UIState& s, const Settings& cfg){
  drawTopBar("BLE Debug", false, "", false);
  int x,y,w,h; card(x,y,w,h);

  g->setTextColor(C_TEXT, C_SURFACE);
  int yy = y + 18;

  g->drawString("Logs incoming BMPCC BLE packets to Serial.", x+14, yy); yy += 18;
  g->drawString("Baud: 115200", x+14, yy); yy += 18;

  String st = String("Logging: ") + (s.bleDbgEnabled ? "ON" : "OFF");
  g->drawString(st, x+14, yy); yy += 18;

  String pk = String("Packets: ") + String((unsigned long)s.bleDbgPackets);
  g->drawString(pk, x+14, yy); yy += 18;

  String lt = String("Last: ") + String(s.bleDbgTag);
  g->drawString(lt, x+14, yy); yy += 18;

  // render first 8 bytes of last packet as hex
  char buf[64];
  size_t n = 8;
  char* p = buf;
  for (size_t i=0;i<n;i++){
    sprintf(p, "%02X", s.bleDbgLast[i]);
    p += 2;
    if (i+1<n){ *p=' '; p++; }
  }
  *p=0;
  g->drawString(String("Data: ")+buf, x+14, yy); yy += 18;

  drawBottomBar("Back", true, s.bleDbgEnabled ? "Stop" : "Start", false);
}

void UIRenderer::drawMarkers(const UIState& s){
  drawTopBar("Markers", true, "Back", false);
  int x,y,w,h; card(x,y,w,h);

  g->setTextColor(C_TEXT, C_SURFACE);
  g->drawString("Select marker:", x+18, y+18);

  int rowY = y + 26;
  int chipW=42, chipH=22, chipR=11;
  int startX = x+18;
  for (int i=0;i<s.markerCount;i++){
    int cx = startX + i*(chipW+8);
    uint32_t fill = (i==s.markerSel) ? C_HI_FILL : 0x202020;
    uint32_t stroke = (i==s.markerSel) ? C_HI_STROKE : C_STROKE;
    g->fillRoundRect(cx, rowY, chipW, chipH, chipR, fill);
    g->drawRoundRect(cx, rowY, chipW, chipH, chipR, stroke);
    char t[6]; snprintf(t,sizeof(t),"M%d", i+1);
    g->setTextDatum(textdatum_t::middle_center);
    g->setTextColor(C_TEXT, fill);
    g->drawString(t, cx+chipW/2, rowY+chipH/2);
    g->setTextDatum(textdatum_t::middle_left);
  }

  const char* opts[] = {"Set Position", "Edit", "Back"};
  int optY = rowY + 40;
  for (int i=0;i<3;i++){
    bool sel = (s.markerMenuSel==i);
    if (sel){
      g->fillRoundRect(x+10, optY-10, w-20, 22, 10, C_HI_FILL);
      g->drawRoundRect(x+10, optY-10, w-20, 22, 10, C_HI_STROKE);
    }
    g->setTextColor(C_TEXT, C_SURFACE);
    g->drawString(opts[i], x+18, optY);

    if (i==0){
      g->setTextDatum(textdatum_t::middle_right);
      char b[12];
      float pct = s.markers[s.markerSel].posPct;
      snprintf(b,sizeof(b),"%02.0f%%", pct);
      g->drawString(b, x+w-18, optY);
      g->setTextDatum(textdatum_t::middle_left);
    }
    optY += 22;
  }

  drawBottomBar("Back", true, "Select", false);
}

void UIRenderer::drawMarkerEdit(const UIState& s){
  drawTopBar("Marker Edit", true, "Back", false);
  int x,y,w,h; card(x,y,w,h);

  const Marker& m = s.markers[s.markerSel];
  g->setTextColor(C_TEXT, C_SURFACE);
  char title[16]; snprintf(title,sizeof(title),"Marker %d", s.markerSel+1);
  g->drawString(title, x+18, y+18);

  int yy = y + 44;
  for (int i=0;i<3;i++){
    bool sel = (s.markerEditSel==i);
    if (sel){
      g->fillRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_FILL);
      g->drawRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_STROKE);
    }
    g->setTextColor(C_TEXT, C_SURFACE);
    if (i==0) g->drawString("Ease", x+18, yy);
    if (i==1) g->drawString("Pause", x+18, yy);
    if (i==2) g->drawString("Pause Sec", x+18, yy);

    g->setTextDatum(textdatum_t::middle_right);
    if (i==0) g->drawString(easeName(m.ease), x+w-18, yy);
    if (i==1) g->drawString(m.pause ? "ON" : "OFF", x+w-18, yy);
    if (i==2){ char b[16]; snprintf(b,sizeof(b),"%us",(unsigned)m.pauseSec); g->drawString(b,x+w-18,yy); }
    g->setTextDatum(textdatum_t::middle_left);

    yy += 22;
  }

  g->setTextColor(C_MUTED, C_SURFACE);
  g->drawString("Rotate: change value", x+18, y+h-26);

  drawBottomBar("Back", true, "Save", false);
}

void UIRenderer::drawSetPos(const UIState& s){
  drawTopBar("Set Position", true, "Back", false);
  int x,y,w,h; card(x,y,w,h);

  g->setTextColor(C_TEXT, C_SURFACE);
  g->drawString("Manual move or jog", x+18, y+18);

  int barX = x+18, barY = y+44, barW = w-36, barH = 14;
  g->fillRoundRect(barX, barY, barW, barH, 7, 0x202020);
  int fillW = (int)(barW * (s.livePosPct/100.0f));
  if (fillW<0) fillW=0;
  if (fillW>barW) fillW=barW;
  g->fillRoundRect(barX, barY, fillW, barH, 7, C_HI_STROKE);

  g->setTextDatum(textdatum_t::middle_center);
  char buf[16]; snprintf(buf,sizeof(buf),"%.0f%%", s.livePosPct);
  g->drawString(buf, barX + barW/2, barY + 28);
  g->setTextDatum(textdatum_t::middle_left);

  g->setTextColor(C_MUTED, C_SURFACE);
  g->drawString("Rotate: jog 1%   Press: Save", x+18, y+88);

  if (s.liveTicks != 0){
    char tbuf[28]; snprintf(tbuf,sizeof(tbuf),"Multiturn ticks: %ld",(long)s.liveTicks);
    g->drawString(tbuf, x+18, y+104);
  }

  g->drawString("Hint: Back saves & exits", x+18, y+120);

  drawBottomBar("Back", true, "Save", false);
}

void UIRenderer::drawRecordTime(const UIState& s, const Settings& cfg){
  drawTopBar("Record Times", true, "Back", false);
  int x,y,w,h; card(x,y,w,h);

  g->setTextColor(C_TEXT, C_SURFACE);
  g->drawString("Pre/Post Record Time", x+18, y+18);

  char pre[24]; fmtTC(pre,sizeof(pre), cfg.preroll);
  char post[24]; fmtTC(post,sizeof(post), cfg.postroll);

  int yy = y+48;

  auto drawRow = [&](int idx, const char* label, const char* val, bool enabled){
    bool sel = (s.recordSel==idx);
    if (sel){
      g->fillRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_FILL);
      g->drawRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_STROKE);
    }
    g->setTextColor(enabled?C_TEXT:C_MUTED, C_SURFACE);
    g->drawString(label, x+18, yy);
    g->setTextDatum(textdatum_t::middle_right);
    g->drawString(val, x+w-18, yy);
    g->setTextDatum(textdatum_t::middle_left);
  };

  drawRow(0, "Pre-roll", pre, true);

  yy += 22;
  {
    bool sel = (s.recordSel==1);
    if (sel){
      g->fillRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_FILL);
      g->drawRoundRect(x+10, yy-10, w-20, 22, 10, C_HI_STROKE);
    }
    g->setTextColor(C_TEXT, C_SURFACE);
    g->drawString("Different post-roll", x+18, yy);
    g->setTextDatum(textdatum_t::middle_right);
    g->drawString(cfg.differentPostroll ? "[x]" : "[ ]", x+w-18, yy);
    g->setTextDatum(textdatum_t::middle_left);
  }

  yy += 22;
  drawRow(2, "Post-roll", post, cfg.differentPostroll);

  yy += 22;
  drawRow(3, "Back", "", true);

  g->setTextColor(C_MUTED, C_SURFACE);
  g->drawString("Press to edit time fields", x+18, y+h-26);

  drawBottomBar("Back", true, s.editing ? "Done" : "Select", false);
}

void UIRenderer::drawWizard(const UIState& s, const Settings& cfg, const HomingData& home){
  drawTopBar("Wizard", true, "Back", false);
  int x,y,w,h; card(x,y,w,h);

  g->setTextColor(C_TEXT, C_SURFACE);

  if (s.wizard == Wizard::MECH_CAL){
    if (s.wizardStep == 0){
      g->drawString("Mechanical Calibration", x+18, y+22);
      g->setTextColor(C_MUTED, C_SURFACE);
      g->drawString("Measure 10.00mm on rail.", x+18, y+50);
      g->drawString("Press Select to begin.", x+18, y+72);
    } else if (s.wizardStep == 1){
      g->drawString("Move to exactly 10mm", x+18, y+22);
      char b1[30]; snprintf(b1,sizeof(b1),"Steps: %ld", (long)s.mechStepsMoved);
      g->drawString(b1, x+18, y+54);
      g->setTextColor(C_MUTED, C_SURFACE);
      g->drawString("Rotate to move, press to save.", x+18, y+84);
    } else {
      g->drawString("Saved steps/mm", x+18, y+22);
      g->setTextColor(C_MUTED, C_SURFACE);
      g->drawString("Back to Settings.", x+18, y+54);
    }
  } else if (s.wizard == Wizard::ENDPOINTS){
    g->drawString("Endpoint Wizard", x+18, y+22);
    g->setTextColor(C_MUTED, C_SURFACE);
    if (s.wizardStep == 0){
      g->drawString("Motor unlocked.", x+18, y+52);
      g->drawString("Move to LEFT end.", x+18, y+74);
      g->drawString("Press Select to capture.", x+18, y+96);
    } else if (s.wizardStep == 1){
      g->drawString("Move to RIGHT end.", x+18, y+52);
      g->drawString("Press Select to capture.", x+18, y+74);
    } else {
      g->drawString(home.valid ? "Saved endpoints." : "Not saved.", x+18, y+52);
      g->drawString("Back to Settings.", x+18, y+74);
    }
  } else if (s.wizard == Wizard::TMC_CURRENT){
    g->drawString("TMC Current Wizard", x+18, y+22);
    g->setTextColor(C_MUTED, C_SURFACE);
    if (s.wizardStep == 0){
      g->drawString("Rotate: adjust RMS current", x+18, y+52);
      g->drawString("Press: save", x+18, y+74);
      g->setTextColor(C_TEXT, C_SURFACE);
      char b[24]; snprintf(b,sizeof(b),"Current: %umA", (unsigned)s.tempCurrentmA);
      g->drawString(b, x+18, y+104);
    } else {
      g->setTextColor(C_TEXT, C_SURFACE);
      char b[32]; snprintf(b,sizeof(b),"Saved: %umA", (unsigned)s.tempCurrentmA);
      g->drawString(b, x+18, y+52);
      g->setTextColor(C_MUTED, C_SURFACE);
      g->drawString("Back to Settings.", x+18, y+74);
    }
  } else if (s.wizard == Wizard::BMPCC_PAIR){
    g->drawString("BMPCC Bluetooth", x+18, y+22);
    g->setTextColor(C_MUTED, C_SURFACE);
    if (s.wizardStep==0){
      g->drawString("Put camera in BT menu.", x+18, y+52);
      g->drawString("Press Select to connect.", x+18, y+74);
      g->drawString("Passcode via Serial.", x+18, y+96);
    } else if (s.wizardStep==1){
      g->drawString("Connecting...", x+18, y+52);
      g->drawString("Enter passcode in Serial", x+18, y+74);
      g->drawString("Monitor @ 115200 + NL.", x+18, y+96);
    } else {
      g->setTextColor(C_TEXT, C_SURFACE);
      g->drawString("Connected!", x+18, y+52);
      g->setTextColor(C_MUTED, C_SURFACE);
      g->drawString("Press Select to finish.", x+18, y+74);
    }
  } else if (s.wizard == Wizard::BMPCC_TIMELAPSE){
    g->drawString("BMPCC Timelapse", x+18, y+22);
    g->setTextColor(C_MUTED, C_SURFACE);

    char b[40];
    snprintf(b, sizeof(b), "Interval: %.1fs", (float)cfg.bmpccTimelapseIntervalMs / 1000.0f);
    g->drawString(b, x+18, y+52);
    g->drawString(cfg.bleToggleTimelapseFlag ? "TL Flag Attempt: ON" : "TL Flag Attempt: OFF", x+18, y+74);

    if (s.wizardStep==0){
      g->drawString("Turn encoder to edit.", x+18, y+96);
      g->drawString("Select: send TL + test", x+18, y+118);
    } else {
      g->drawString("Select: toggle record", x+18, y+96);
      g->drawString("Back: finish", x+18, y+118);
    }
  } else {
    g->drawString("Wizard (placeholder)", x+18, y+22);
  }

  drawBottomBar("Back", true, "Select", false);
}

void UIRenderer::drawTest(const UIState& s, const Settings& cfg, const HomingData& home){
  drawTopBar("Testing", true, "Back", false);

  int x,y,w,h; card(x,y,w,h);

  g->setTextColor(C_TEXT, C_SURFACE);
  g->drawString("Motor + Encoder Test", x+18, y+18);

  // Readouts
  g->setTextColor(C_MUTED, C_SURFACE);
  g->drawString("Rotate: jog   Press: speed", x+18, y+44);

  g->setTextColor(C_TEXT, C_SURFACE);
  char b1[36]; snprintf(b1,sizeof(b1),"Multiturn ticks: %ld", (long)s.liveTicks);
  g->drawString(b1, x+18, y+70);

  // Raw angle approximation (ticks mod 4096)
  int32_t raw = (int32_t)((s.liveTicks % 4096 + 4096) % 4096);
  char b2[28]; snprintf(b2,sizeof(b2),"Raw angle: %ld", (long)raw);
  g->drawString(b2, x+18, y+92);

  // If endpoints calibrated, show percent
  if (home.valid){
    char b3[24]; snprintf(b3,sizeof(b3),"Pos: %.1f%%", s.livePosPct);
    g->drawString(b3, x+18, y+114);
  } else {
    g->setTextColor(C_MUTED, C_SURFACE);
    g->drawString("Endpoints not set (OK).", x+18, y+114);
    g->setTextColor(C_TEXT, C_SURFACE);
  }

  // Auto toggle pill on bottom-right
  const char* speedName = (s.testSpeedSel==0) ? "Slow" : (s.testSpeedSel==1 ? "Med" : "Fast");
  char b4[40]; snprintf(b4,sizeof(b4),"Speed: %s", speedName);
  g->setTextColor(C_MUTED, C_SURFACE);
  g->drawString(b4, x+18, y+h-26);

  drawBottomBar("Dir", true, s.testAuto ? "Auto ON" : "Auto OFF", false);

  // Direction hint
  g->setTextColor(C_MUTED, C_SURFACE);
  g->setTextDatum(textdatum_t::middle_right);
  g->drawString(s.testDir>0 ? "Dir: +" : "Dir: -", x+w-18, y+h-26);
  g->setTextDatum(textdatum_t::middle_left);
  (void)cfg;
}

void UIRenderer::drawRun(const UIState& s, const Settings& cfg){
  drawTopBar("Running", false, "", false);
  int x,y,w,h; card(x,y,w,h);

  int barX = x+18, barY = y+70, barW = w-36, barH = 14;
  g->fillRoundRect(barX, barY, barW, barH, 7, 0x202020);
  int fillW = (int)(barW * (s.runProgress/100.0f));
  if (fillW<0) fillW=0;
  if (fillW>barW) fillW=barW;
  g->fillRoundRect(barX, barY, fillW, barH, 7, C_HI_STROKE);

  g->setTextColor(C_TEXT, C_SURFACE);
  g->drawString("Press to Cancel", x+18, y+32);
  drawBottomBar("Cancel", false, "", false);
}

void UIRenderer::drawPopup(const UIState& s){
  g->fillRect(0,0,ui.W,ui.H, C_BG);
  g->fillRoundRect(40, 50, 240, 70, 16, C_SURFACE);
  g->setTextColor(C_TEXT, C_SURFACE);
  g->setTextDatum(textdatum_t::middle_center);
  g->drawString("Cancel move?", 160, 72);
  g->setTextDatum(textdatum_t::middle_left);
  pill(70, 90, 80, 28, "No",  s.popupSel==0, true);
  pill(170, 90, 80, 28, "Yes", s.popupSel==1, true);
}

void UIRenderer::render(const UIState& s, const Settings& cfg, const HomingData& home){
  g->fillScreen(C_BG);
  switch(s.screen){
    case Screen::BOOT: drawBoot(s); break;
    case Screen::MAIN: drawMain(s); break;
    case Screen::SETTINGS: drawSettings(s,cfg,home); break;
    case Screen::BLE_DEBUG: drawBleDebug(s,cfg); break;
    case Screen::MARKERS: drawMarkers(s); break;
    case Screen::MARKER_EDIT: drawMarkerEdit(s); break;
    case Screen::SET_POS: drawSetPos(s); break;
    case Screen::RECORD_TIME: drawRecordTime(s,cfg); break;
    case Screen::WIZARD: drawWizard(s,cfg,home); break;
    case Screen::TEST: drawTest(s,cfg,home); break;
    case Screen::RUN: drawRun(s,cfg); break;
    case Screen::POPUP: drawPopup(s); break;
  }
}