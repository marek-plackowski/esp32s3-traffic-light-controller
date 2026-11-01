#include <Arduino.h>
#include <TM1637Display.h>
#include "TrafficLight.h"

// Traffic light pins
#define RED_PIN 4
#define YELLOW_PIN 5
#define GREEN_PIN 6

// TM1637 display pins
#define CLK_PIN 7
#define DIO_PIN 15

TrafficLight junctionLight(RED_PIN, YELLOW_PIN, GREEN_PIN);
TM1637Display display(CLK_PIN, DIO_PIN);

int lastDisplayedSeconds = -1;

void setup() {
  Serial.begin(115200);
  delay(500);

  display.setBrightness(0x0a);
  display.clear();
  
  Serial.println("\n[SYSTEM] Traffic Light with Countdown Timer Initialized");
  junctionLight.begin();
}

void loop() {
  junctionLight.update();

  int remaining = junctionLight.getRemainingSeconds();

  if (remaining != lastDisplayedSeconds) {
    lastDisplayedSeconds = remaining;
    display.showNumberDec(remaining);
    Serial.printf("[TIMER] Remaining: %d s\n", remaining);
  }
}
