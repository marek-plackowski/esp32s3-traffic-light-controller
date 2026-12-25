#include <unity.h>
#include <cstdint>
#include "TrafficLightFSM.h"

static TrafficLightFSM fsm;

void setUp() {
    fsm = TrafficLightFSM();
}

void tearDown() {
}

static void assertOutputs(bool expectedRed, bool expectedYellow, bool expectedGreen) {
    LightOutputs out = fsm.getOutputs();
    TEST_ASSERT_EQUAL(expectedRed, out.red);
    TEST_ASSERT_EQUAL(expectedYellow, out.yellow);
    TEST_ASSERT_EQUAL(expectedGreen, out.green);
}

void test_initial_state_after_begin() {
    fsm.begin(1000);

    TEST_ASSERT_EQUAL(LightState::RED, fsm.getState());
    assertOutputs(true, false, false);
    TEST_ASSERT_EQUAL_UINT8(10, fsm.getRemainingSeconds(1000));
}

void test_no_transition_before_duration_expires() {
    fsm.begin(0);

    TEST_ASSERT_FALSE(fsm.update(0));
    TEST_ASSERT_FALSE(fsm.update(5000));
    TEST_ASSERT_FALSE(fsm.update(9999));

    TEST_ASSERT_EQUAL(LightState::RED, fsm.getState());
    assertOutputs(true, false, false);
    TEST_ASSERT_EQUAL_UINT8(1, fsm.getRemainingSeconds(9999));
}

void test_full_traffic_light_cycle() {
    uint32_t t = 500;
    fsm.begin(t);

    // RED (10 s) -> RED_YELLOW (2 s)
    t += TrafficLightFSM::DURATION_RED_MS;
    TEST_ASSERT_TRUE(fsm.update(t));
    TEST_ASSERT_EQUAL(LightState::RED_YELLOW, fsm.getState());
    assertOutputs(true, true, false);

    // RED_YELLOW (2 s) -> GREEN (10 s)
    t += TrafficLightFSM::DURATION_RED_YELLOW_MS;
    TEST_ASSERT_TRUE(fsm.update(t));
    TEST_ASSERT_EQUAL(LightState::GREEN, fsm.getState());
    assertOutputs(false, false, true);

    // GREEN (10 s) -> YELLOW (2 s)
    t += TrafficLightFSM::DURATION_GREEN_MS;
    TEST_ASSERT_TRUE(fsm.update(t));
    TEST_ASSERT_EQUAL(LightState::YELLOW, fsm.getState());
    assertOutputs(false, true, false);

    // YELLOW (2 s) -> RED (10 s)
    t += TrafficLightFSM::DURATION_YELLOW_MS;
    TEST_ASSERT_TRUE(fsm.update(t));
    TEST_ASSERT_EQUAL(LightState::RED, fsm.getState());
    assertOutputs(true, false, false);
}

void test_remaining_seconds_ceiling_and_expiry() {
    fsm.begin(1000);

    TEST_ASSERT_EQUAL_UINT8(10, fsm.getRemainingSeconds(1000));  // 10000 ms left
    TEST_ASSERT_EQUAL_UINT8(10, fsm.getRemainingSeconds(1001));  // 9999 ms left
    TEST_ASSERT_EQUAL_UINT8(10, fsm.getRemainingSeconds(1999));  // 9001 ms left
    TEST_ASSERT_EQUAL_UINT8(9, fsm.getRemainingSeconds(2000));   // 9000 ms left
    TEST_ASSERT_EQUAL_UINT8(1, fsm.getRemainingSeconds(10999));  // 1 ms left
    TEST_ASSERT_EQUAL_UINT8(0, fsm.getRemainingSeconds(11000));  // expired
    TEST_ASSERT_EQUAL_UINT8(0, fsm.getRemainingSeconds(15000));  // well past expiry
}

void test_uint32_millis_rollover_safety() {
    constexpr uint32_t start = UINT32_MAX - 5000U;
    fsm.begin(start);

    // Exactly at UINT32_MAX (5000 ms elapsed)
    TEST_ASSERT_FALSE(fsm.update(UINT32_MAX));
    TEST_ASSERT_EQUAL_UINT8(5, fsm.getRemainingSeconds(UINT32_MAX));

    // Wrapped past 0: 9999 ms elapsed
    uint32_t justBeforeTransition = static_cast<uint32_t>(start + 9999U);
    TEST_ASSERT_FALSE(fsm.update(justBeforeTransition));
    TEST_ASSERT_EQUAL_UINT8(1, fsm.getRemainingSeconds(justBeforeTransition));

    // Wrapped past 0: 10000 ms elapsed -> transition to RED_YELLOW
    uint32_t atTransition = static_cast<uint32_t>(start + 10000U);
    TEST_ASSERT_TRUE(fsm.update(atTransition));
    TEST_ASSERT_EQUAL(LightState::RED_YELLOW, fsm.getState());
}

void test_begin_resets_from_active_state() {
    fsm.begin(0);
    TEST_ASSERT_TRUE(fsm.update(10000)); // RED -> RED_YELLOW
    TEST_ASSERT_TRUE(fsm.update(12000)); // RED_YELLOW -> GREEN
    TEST_ASSERT_EQUAL(LightState::GREEN, fsm.getState());

    fsm.begin(50000);
    TEST_ASSERT_EQUAL(LightState::RED, fsm.getState());
    assertOutputs(true, false, false);
    TEST_ASSERT_EQUAL_UINT8(10, fsm.getRemainingSeconds(50000));
}

void test_update_after_overshoot_anchors_new_phase() {
    fsm.begin(0);

    // Delayed update by 500 ms: advances one phase and anchors RED_YELLOW at 10500 ms
    TEST_ASSERT_TRUE(fsm.update(10500));
    TEST_ASSERT_EQUAL(LightState::RED_YELLOW, fsm.getState());

    // RED_YELLOW (2000 ms) should expire at 12500 ms, not 12000 ms
    TEST_ASSERT_FALSE(fsm.update(12499));
    TEST_ASSERT_TRUE(fsm.update(12500));
    TEST_ASSERT_EQUAL(LightState::GREEN, fsm.getState());
}

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    UNITY_BEGIN();
    RUN_TEST(test_initial_state_after_begin);
    RUN_TEST(test_no_transition_before_duration_expires);
    RUN_TEST(test_full_traffic_light_cycle);
    RUN_TEST(test_remaining_seconds_ceiling_and_expiry);
    RUN_TEST(test_uint32_millis_rollover_safety);
    RUN_TEST(test_begin_resets_from_active_state);
    RUN_TEST(test_update_after_overshoot_anchors_new_phase);
    return UNITY_END();
}