#include "TrafficLight.h"

// Parameterized constructor uses member initializer list
TrafficLight::TrafficLight(uint8_t rPIN, uint8_t yPIN, uint8_t gPIN) : pinRed(rPIN),
pinYellow(yPIN), pinGreen(gPIN), currentState(LightState::RED), lastStateChange(0) {}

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
    }

void TrafficLight::update() {
    unsigned long now = millis();

    switch (currentState) {
        case LightState::RED:
            if(now - lastStateChange >= 10000) {
                currentState = LightState::RED_YELLOW;
                applyOutputs(true, true, false);
                lastStateChange = now;     
                Serial.printf("[%lu ms] [STATE] RED + YELLOW (Get ready)\n", now);          
            }
            break;
            
        case LightState::RED_YELLOW:
            if(now - lastStateChange >= 2000) {
                currentState = LightState::GREEN;
                applyOutputs(false, false, true);
                lastStateChange = now;
                Serial.printf("[%lu ms] [STATE] GREEN (Go)\n", now);
            }
            break;

        case LightState::GREEN:
            if(now - lastStateChange >= 10000) {
                currentState = LightState::YELLOW;
                applyOutputs(false, true, false);
                lastStateChange = now;
                Serial.printf("[%lu ms] [STATE] YELLOW (Attension)\n", now);
            }
            break;

        case LightState::YELLOW:
            if(now - lastStateChange >= 2000) {
                currentState = LightState::RED;
                applyOutputs(true, false, false);
                lastStateChange = now;
                Serial.printf("[%lu ms] [STATE] RED (Stop)\n", now);
            }
            break;
    }
}
