#pragma once
#include <Arduino.h>

enum class LightState {
    RED,
    RED_YELLOW,
    GREEN,
    YELLOW
};

class TrafficLight {
private:
    // Output pins
    const uint8_t pinRed;
    const uint8_t pinYellow;
    const uint8_t pinGreen;
    
    LightState currentState;
    unsigned long lastStateChange;

    void applyOutputs(bool r, bool y, bool g);

public:
    TrafficLight(uint8_t rPin, uint8_t yPin, uint8_t gPin);

    void begin();
    void update();
};