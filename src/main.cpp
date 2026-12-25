#include <Arduino.h>
#include <TM1637Display.h>
#include "TrafficLightFSM.h"
#include "TrafficLightDriver.h"

// GPIO pin assignments
constexpr uint8_t RED_PIN = 4;
constexpr uint8_t YELLOW_PIN = 5;
constexpr uint8_t GREEN_PIN = 6;
constexpr uint8_t CLK_PIN = 7;
constexpr uint8_t DIO_PIN = 15;

constexpr uint8_t DISPLAY_BRIGHTNESS = 0x0a;
constexpr unsigned long SERIAL_BAUD_RATE = 115200;

TrafficLightFSM lightFsm;
TrafficLightDriver lightDriver(RED_PIN, YELLOW_PIN, GREEN_PIN);
TM1637Display display(CLK_PIN, DIO_PIN);

int lastDisplayedSeconds = -1;

/**
 * @brief Converts a LightState enum value to a human-readable log label.
 */
static const char* stateToString(LightState state) {
    switch (state) {
    case LightState::RED: return "RED (Stop)";
    case LightState::RED_YELLOW: return "RED + YELLOW (Get ready)";
    case LightState::GREEN: return "GREEN (Go)";
    case LightState::YELLOW: return "YELLOW (Attention)";
    default: return "UNKNOWN";
    }
}

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(500);

    display.setBrightness(DISPLAY_BRIGHTNESS);
    display.clear();

    uint32_t now = millis();
    lightDriver.begin();
    lightFsm.begin(now);
    lightDriver.apply(lightFsm.getOutputs());

    Serial.println("\n[SYSTEM] Traffic Light with Countdown Timer Initialized");
    Serial.printf("[%lu ms] [STATE] %s\n", static_cast<unsigned long>(now),
                  stateToString(lightFsm.getState()));
}

void loop() {
    uint32_t now = millis();

    if (lightFsm.update(now)) {
        lightDriver.apply(lightFsm.getOutputs());
        Serial.printf("[%lu ms] [STATE] %s\n", static_cast<unsigned long>(now),
                      stateToString(lightFsm.getState()));
    }

    int remaining = static_cast<int>(lightFsm.getRemainingSeconds(now));
    if (remaining != lastDisplayedSeconds) {
        lastDisplayedSeconds = remaining;
        display.showNumberDec(remaining);
        Serial.printf("[TIMER] Remaining: %d s\n", remaining);
    }
}
