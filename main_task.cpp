#include "main_task.h"
#include <cmath>
#include <algorithm>

// --- The Control Loop ---
// This function runs cyclically (e.g., every 20ms).
void MainTask::Update() {
    // 1. Process Logic
    // Convert voltage to duration:
    // 0V -> 0ms (Fastest)
    // 10V -> 500ms (Slowest)
    const Duration t = static_cast<int>(analog_voltage_in * 50) * 1ms;
    const Duration t2 = static_cast<int>(analog_voltage_in_2 * 50) * 1ms;

    // 2. Execute Generator
    // If 'switch_in' is true, toggle 'blink_out' with ON/OFF time 't'.
    generator(switch_in, t, t, blink_out);
    generator_2(switch_in, t2, t2, blink_out_2);

    // 3. Map Output
    // For visualization, output 10V when blink_out is true, 0V otherwise.
    analog_out = blink_out ? 10.0f : 0.0f;
    analog_out_2 = blink_out_2 ? 10.0f : 0.0f;

    // calculate voltage diff and 4-bit binary encoding
    // absolute difference between inputs: |V1 - V2| in volt (0.0V to 10V)
    const float volt_diff = std::abs(analog_voltage_in - analog_voltage_in_2);

    // map voltage difference (0V-10V) to rounded integer (0 to 10)
    // 0V diff -> 0000, 1V diff -> DO4 on (0001), 2V diff -> DO3 on (0010), 3V diff -> DO3+DO4 on (0011)...
    const int binary_val = std::clamp(static_cast<int>(std::round(volt_diff)), 0, 10);

    diff_bit0_out = (binary_val & 0x01) != 0;
    diff_bit1_out = (binary_val & 0x02) != 0;
    diff_bit2_out = (binary_val & 0x04) != 0;
    diff_bit3_out = (binary_val & 0x08) != 0;
}