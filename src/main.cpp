#include <Arduino.h>
#include "TrafficLight.h"

// Creating instances of the signaler on GPIO 4, 5 and 6.
TrafficLight junctionLight(4, 5, 6);

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("[SYSTEM] Traffic Light Module Initialized");
  junctionLight.begin();
}

void loop() {
  junctionLight.update();
}
