#pragma once
#include <Arduino.h>

/**
 * @enum LightState
 * @brief Represents the individual phases of a standard traffic light cycle.
 */
enum class LightState {
    RED,
    RED_YELLOW,
    GREEN,
    YELLOW
};

/**
 * @class TrafficLight
 * @brief Manages a non-blocking traffic light state machine with synchronized timing.
 */
class TrafficLight {
private:
    static constexpr unsigned long DURATION_RED = 10000;
    static constexpr unsigned long DURATION_RED_YELLOW = 2000;
    static constexpr unsigned long DURATION_GREEN = 10000;
    static constexpr unsigned long DURATION_YELLOW = 2000;

    // Output pins
    const uint8_t pinRed;
    const uint8_t pinYellow;
    const uint8_t pinGreen;
    
    LightState currentState;
    unsigned long lastStateChange;
    unsigned long currentDuration;

    void applyOutputs(bool r, bool y, bool g);

public:
    /**
     * @brief Constructs a new TrafficLight controller.
     * @param rPin GPIO pin connected to the Red LED.
     * @param yPin GPIO pin connected to the Yellow LED.
     * @param gPin GPIO pin connected to the Green LED.
     */
    TrafficLight(uint8_t rPin, uint8_t yPin, uint8_t gPin);

    /**
     * @brief Configures GPIO pin modes, applies the initial RED state, and starts the internal timer.
     */
    void begin();

    /**
     * @brief Non-blocking state machine tick. Must be invoked repeatedly inside loop().
     */
    void update();

    /**
     * @brief Returns the remaining time for the current state in whole seconds.
     * @return Remaining duration in seconds, rounded up (0 when expired).
     */
    uint8_t getRemainingSeconds() const;
};