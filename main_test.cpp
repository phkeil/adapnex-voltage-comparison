#include "adapnex.h"

#include <gtest/gtest.h>

#include "main_task.h"

// Test Case 1: Verify logic with low voltage (Fast Blink)
TEST_F(Simulation, MainTaskFastBlink) {
    // Setup a virtual scheduler
    const auto main_group = Application::CreateCyclicTaskGroup(10ms, 0);
    const auto main_task = main_group->CreateTask<MainTask>();

    // 1. Simulate Inputs
    main_task->switch_in = true;
    main_task->analog_voltage_in = 2; // 2V -> 100ms duration (Period 200ms)

    // 2. Advance time and check state
    for (int i = 0; i < 10; ++i) {
        Simulate(100ms);
        ASSERT_TRUE(main_task->blink_out); // Should be ON
        Simulate(100ms);
        ASSERT_FALSE(main_task->blink_out); // Should be OFF
    }
}

// Test Case 2: Verify logic with high voltage (Slow Blink)
TEST_F(Simulation, MainTaskSlowBlink) {
    const auto main_group = Application::CreateCyclicTaskGroup(10ms, 0);
    const auto main_task = main_group->CreateTask<MainTask>();

    main_task->switch_in = true;
    main_task->analog_voltage_in = 5; // 5V -> 250ms duration (Period 500ms)

    for (int i = 0; i < 10; ++i) {
        Simulate(250ms);
        ASSERT_TRUE(main_task->blink_out);
        Simulate(250ms);
        ASSERT_FALSE(main_task->blink_out);
    }
}

// Test Case 3: Verify Channel 2 and Voltage Difference Binary Encoding
TEST_F(Simulation, VoltageDifferenceBinaryEncoding) {
    const auto main_group = Application::CreateCyclicTaskGroup(20ms, 0);
    const auto main_task = main_group->CreateTask<MainTask>();

    main_task->switch_in = true;

    // Test 1: No difference (5V - 5V = 0V -> 0000)
    main_task->analog_voltage_in = 5.0f;
    main_task->analog_voltage_in_2 = 5.0f;
    Simulate(20ms);

    EXPECT_FALSE(main_task->diff_bit0_out);
    EXPECT_FALSE(main_task->diff_bit1_out);
    EXPECT_FALSE(main_task->diff_bit2_out);
    EXPECT_FALSE(main_task->diff_bit3_out);

    // Test 2: Small difference (5V - 4.6V = 0.4V -> 0V -> 0000)
    main_task->analog_voltage_in = 5.0f;
    main_task->analog_voltage_in_2 = 4.6f;
    Simulate(20ms);

    EXPECT_FALSE(main_task->diff_bit0_out);
    EXPECT_FALSE(main_task->diff_bit1_out);
    EXPECT_FALSE(main_task->diff_bit2_out);
    EXPECT_FALSE(main_task->diff_bit3_out);

    // Test 3: Difference 3V (8V - 5V = 3V -> binary 3: 0011 -> Bit1=1, Bit0=1)
    main_task->analog_voltage_in = 8.0f;
    main_task->analog_voltage_in_2 = 5.0f;
    Simulate(20ms);

    EXPECT_TRUE(main_task->diff_bit0_out);  // DO4 (LSB)
    EXPECT_TRUE(main_task->diff_bit1_out);  // DO3
    EXPECT_FALSE(main_task->diff_bit2_out); // DO2
    EXPECT_FALSE(main_task->diff_bit3_out); // DO1 (MSB)

    // Test 4: Difference 10V (10V - 0V = 10V -> binary 10: 1010 -> Bit3=1, Bit1=1)
    main_task->analog_voltage_in = 10.0f;
    main_task->analog_voltage_in_2 = 0.0f;
    Simulate(20ms);

    EXPECT_FALSE(main_task->diff_bit0_out); // DO4 (LSB)
    EXPECT_TRUE(main_task->diff_bit1_out);  // DO3
    EXPECT_FALSE(main_task->diff_bit2_out); // DO2
    EXPECT_TRUE(main_task->diff_bit3_out);  // DO1 (MSB)
}
