#include "TrafficLightDriver.h"

TrafficLightDriver::TrafficLightDriver(uint8_t rPin, uint8_t yPin, uint8_t gPin)
    : pinRed(rPin), pinYellow(yPin), pinGreen(gPin) {
}

void TrafficLightDriver::begin() {
    pinMode(pinRed, OUTPUT);
    pinMode(pinYellow, OUTPUT);
    pinMode(pinGreen, OUTPUT);
}

void TrafficLightDriver::apply(const LightOutputs& outputs) {
    digitalWrite(pinRed, outputs.red ? HIGH : LOW);
    digitalWrite(pinYellow, outputs.yellow ? HIGH : LOW);
    digitalWrite(pinGreen, outputs.green ? HIGH : LOW);
}
