#pragma once

#include "adapnex.h"
#include <cmath>
#include <algorithm>

class MainTask final : public Task {
public:
    // --- Interface Variables ---
    // These are simple C++ types, effectively our "Software IO".

    // Inputs
    bool switch_in = false;         // Digital input from switch
    float analog_voltage_in = 0.0f; // Analog input from potentiometer (0-10V)
    float analog_voltage_in_2 = 0.0f; // Analog input from potentiometer (0-10V)

    // Outputs
    bool blink_out = false;  // Digital output for LED state
    bool blink_out_2 = false;// Digital output for Channel 2 state
    float analog_out = 0.0f; // For the visualization in the simulator
    float analog_out_2 = 0.0f; // For the visualization in the simulator (Channel 2)

    // binary difference outputs
    bool diff_bit0_out = false; // LSB (Mapped to DO4)
    bool diff_bit1_out = false; // Bit 1 (Mapped to DO3)
    bool diff_bit2_out = false; // Bit 2 (Mapped to DO2)
    bool diff_bit3_out = false; // MSB (Mapped to DO1)

private:
    // --- Function Blocks ---
    // Instantiate a standard Square Wave Generator.
    // This block maintains its own internal timer state.
    SquareWaveGenerator generator;
    SquareWaveGenerator generator_2;

    // --- The Control Loop ---
    // This function runs cyclically (e.g., every 20ms).
    void Update() override;
};
