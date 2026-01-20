#include <Arduino.h>
#include "../lib/App/App.h"

App app;

void setup() {
  // EARLY print (before anything else)
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("[SlidePilot] setup() reached");

  app.begin();
}

void loop() {
  app.tick();
}