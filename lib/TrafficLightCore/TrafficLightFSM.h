#pragma once
#include <cstdint>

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
 * @struct LightOutputs
 * @brief Logical ON/OFF state of the three traffic light lamps, decoupled from hardware GPIO.
 */
struct LightOutputs {
    bool red;
    bool yellow;
    bool green;
};

/**
 * @class TrafficLightFSM
 * @brief Hardware-independent, non-blocking finite state machine for a traffic light controller.
 */
class TrafficLightFSM {
public:
    static constexpr uint32_t DURATION_RED_MS = 10000;
    static constexpr uint32_t DURATION_RED_YELLOW_MS = 2000;
    static constexpr uint32_t DURATION_GREEN_MS = 10000;
    static constexpr uint32_t DURATION_YELLOW_MS = 2000;

    /**
     * @brief Constructs a new TrafficLightFSM initialized to the RED state.
     */
    TrafficLightFSM();

    /**
     * @brief Resets the state machine to RED and anchors the internal phase timer.
     * @param nowMs Current monotonic timestamp in milliseconds.
     */
    void begin(uint32_t nowMs);

    /**
     * @brief Evaluates elapsed time and advances to the next phase when the current duration expires.
     * @param nowMs Current monotonic timestamp in milliseconds.
     * @return True if a state transition occurred, false otherwise.
     */
    bool update(uint32_t nowMs);

    /**
     * @brief Returns the active traffic light phase.
     * @return Current LightState value.
     */
    LightState getState() const;

    /**
     * @brief Maps the active phase to logical LED output states.
     * @return LightOutputs struct indicating which lamps should be active.
     */
    LightOutputs getOutputs() const;

    /**
     * @brief Calculates the remaining duration of the current phase in whole seconds.
     * @param nowMs Current monotonic timestamp in milliseconds.
     * @return Remaining seconds rounded up via integer ceiling division (0 when expired).
     */
    uint8_t getRemainingSeconds(uint32_t nowMs) const;

private:
    LightState currentState;
    uint32_t lastStateChangeMs;
    uint32_t currentDurationMs;
};