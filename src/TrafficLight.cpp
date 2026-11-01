#include "TrafficLight.h"

// Parameterized constructor uses member initializer list
TrafficLight::TrafficLight(uint8_t rPIN, uint8_t yPIN, uint8_t gPIN) : pinRed(rPIN),
pinYellow(yPIN), pinGreen(gPIN), currentState(LightState::RED), lastStateChange(0), 
currentDuration(DURATION_RED) {}

void TrafficLight::applyOutputs(bool r, bool y, bool g) {
    digitalWrite(pinRed, r ? HIGH : LOW);
    digitalWrite(pinYellow, y ? HIGH : LOW);
    digitalWrite(pinGreen, g ? HIGH : LOW);
}

void TrafficLight::begin() {
    pinMode(pinRed, OUTPUT);
    pinMode(pinYellow, OUTPUT);
    pinMode(pinGreen, OUTPUT);
    applyOutputs(true, false, false);
    lastStateChange = millis();
    Serial.printf("[%lu ms] [STATE] RED (Stop)\n", lastStateChange);
}

void TrafficLight::update() {
    unsigned long now = millis();

    switch (currentState) {
        case LightState::RED:
            if(now - lastStateChange >= currentDuration) {
                currentState = LightState::RED_YELLOW;
                currentDuration = DURATION_RED_YELLOW;
                applyOutputs(true, true, false);
                lastStateChange = now;     
                Serial.printf("[%lu ms] [STATE] RED + YELLOW (Get ready)\n", now);          
            }
            break;
            
        case LightState::RED_YELLOW:
            if(now - lastStateChange >= currentDuration) {
                currentState = LightState::GREEN;
                currentDuration = DURATION_GREEN;
                applyOutputs(false, false, true);
                lastStateChange = now;
                Serial.printf("[%lu ms] [STATE] GREEN (Go)\n", now);
            }
            break;

        case LightState::GREEN:
            if(now - lastStateChange >= currentDuration) {
                currentState = LightState::YELLOW;
                currentDuration = DURATION_YELLOW;
                applyOutputs(false, true, false);
                lastStateChange = now;
                Serial.printf("[%lu ms] [STATE] YELLOW (Attention)\n", now);
            }
            break;

        case LightState::YELLOW:
            if(now - lastStateChange >= currentDuration) {
                currentState = LightState::RED;
                currentDuration = DURATION_RED;
                applyOutputs(true, false, false);
                lastStateChange = now;
                Serial.printf("[%lu ms] [STATE] RED (Stop)\n", now);
            }
            break;
    }
}

uint8_t TrafficLight::getRemainingSeconds() const {
    unsigned long elapsed = millis() - lastStateChange;
    if (elapsed >= currentDuration) return 0;
    // Integer ceiling division (+999 ms) ensures countdown displays
    // full remaining seconds (e.g., 10 down to 1) instead of truncating prematurely.
    return (currentDuration - elapsed + 999)/1000;
}

