# SlidePilot (LilyGO T-Display S3) — v0.3

**New in v0.3**
- Markers flow: MAIN → timeline → MARKERS → Set Position / Edit
- Marker edit: Ease, Pause, Pause Seconds
- Endpoint Wizard (manual, reliable for senseless setup): capture AS5600 ticks for LEFT/RIGHT ends
- Record Times screen: Pre/Post timecode (00h 00m 00s 00f) + "Different post-roll" checkbox
- TMC Current Wizard (basic): rotate adjusts RMS current, press saves

**Controls**
- Rotary rotate: Left/Right
- Rotary press: Select
- BOOT: top-right pill action (where present)
- IO14: bottom-right pill action (where present)

**Important**
- LCD power enable: GPIO15 HIGH is set in Display init.
- Homing at boot is still attempted, but endpoint wizard is the recommended calibration for a fully senseless build.

## v0.6
- Running screen now shows phase + remaining timecode + REC indicator.
- Added Testing Mode toggle (skips boot homing) with fixed-step jog fallback.
- Motor default microsteps set to 256 for all moves.

Note: Testing Mode defaults to ON in this build so it won't try to home on first power-up.

## v0.6
- Added Motor + Encoder Test screen (Settings).
  - Rotate jogs the motor; press cycles speed; IO14 toggles Auto jog; BOOT goes back.
  - Live readout: multiturn ticks + raw angle.


## Include Path Fix (v0.8)
- PlatformIO build_flags now adds `-Ilib`.
- All internal includes normalized to `HW/...`, `UI/...`, `BLE/...`, `Storage/...`.

## v0.9
- Fixed src/main.cpp to use PlatformIO include paths (no ../lib/ includes).
- Use `#include "App/App.h"` with `-Ilib` in platformio.ini.
