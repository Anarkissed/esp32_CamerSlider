#pragma once
#include <stdint.h>

class LGFX;
struct UIState;
struct Settings;
struct HomingData;

class UIRenderer {
public:
  // Inline so the linker can never miss it.
  void begin(LGFX* lcd) { g = lcd; }

  // Temporary inline stub so the linker can never miss it.
  // We will replace this with the real renderer once input/motor/encoder are proven.
  void draw(const UIState& s, const Settings& cfg, const HomingData& home) {
    (void)s; (void)cfg; (void)home;
    // no-op for now
  }

private:
  LGFX* g = nullptr;
};