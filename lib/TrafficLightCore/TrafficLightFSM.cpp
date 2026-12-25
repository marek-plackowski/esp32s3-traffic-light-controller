#include "TrafficLightFSM.h"

TrafficLightFSM::TrafficLightFSM()
    : currentState(LightState::RED),
      lastStateChangeMs(0),
      currentDurationMs(DURATION_RED_MS) {
}

void TrafficLightFSM::begin(uint32_t nowMs) {
    currentState = LightState::RED;
    currentDurationMs = DURATION_RED_MS;
    lastStateChangeMs = nowMs;
}

bool TrafficLightFSM::update(uint32_t nowMs) {
    if (nowMs - lastStateChangeMs < currentDurationMs) {
        return false;
    }

    switch (currentState) {
    case LightState::RED:
        currentState = LightState::RED_YELLOW;
        currentDurationMs = DURATION_RED_YELLOW_MS;
        break;
    case LightState::RED_YELLOW:
        currentState = LightState::GREEN;
        currentDurationMs = DURATION_GREEN_MS;
        break;
    case LightState::GREEN:
        currentState = LightState::YELLOW;
        currentDurationMs = DURATION_YELLOW_MS;
        break;
    case LightState::YELLOW:
        currentState = LightState::RED;
        currentDurationMs = DURATION_RED_MS;
        break;
    }

    lastStateChangeMs = nowMs;
    return true;
}

LightState TrafficLightFSM::getState() const {
    return currentState;
}

LightOutputs TrafficLightFSM::getOutputs() const {
    switch (currentState) {
    case LightState::RED: return {true, false, false};
    case LightState::RED_YELLOW: return {true, true, false};
    case LightState::GREEN: return {false, false, true};
    case LightState::YELLOW: return {false, true, false};
    }
    return {false, false, false};
}

uint8_t TrafficLightFSM::getRemainingSeconds(uint32_t nowMs) const {
    uint32_t elapsed = nowMs - lastStateChangeMs;
    if (elapsed >= currentDurationMs) {
        return 0;
    }
    return static_cast<uint8_t>((currentDurationMs - elapsed + 999U) / 1000U);
}
