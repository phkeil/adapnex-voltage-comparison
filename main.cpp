#include "adapnex.h"

#include "main_task.h"

// The 'setup' function is the entry point for Adapnex applications
void setup() {
    // --- 1. Configure the Scheduler ---
    // Create a Cyclic Task Group that runs every 20ms.
    const auto main_group = Application::CreateCyclicTaskGroup(20ms, 0);

    // Instantiate our control logic task
    const auto main_task = main_group->CreateTask<MainTask>();

    // --- 2. Configure Hardware Drivers ---
    // Add the driver for the WAGO Compact Controller 100.
    const auto io_driver = main_group->CreateTask<CC100IODriver>();

    // --- 3. Wiring ---
    // The '>>' and '<<' operators represent physical signal flow.

    // Connect Inputs: Driver >> Task
    io_driver->DI1 >> main_task->switch_in;         // Map DI1 to 'switch_in'
    io_driver->AI1 >> main_task->analog_voltage_in; // Map AI1 to 'analog_voltage_in'
    io_driver->AI2 >> main_task->analog_voltage_in_2; // Map AI2 to 'analog_voltage_in'

    // Connect Outputs: Driver << Task
    // io_driver->DO1 << main_task->blink_out;  // Map 'blink_out' to DO1
    io_driver->AO1 << main_task->analog_out; // Map 'analog_out' to AO1
    io_driver->AO2 << main_task->analog_out_2; // Map 'analog_out_2' to AO2

    // connect 4-bit binary difference (0 to 10) to DO4..DO1
    io_driver->DO4 << main_task->diff_bit0_out; // DO4 = LSB (Bit 0)
    io_driver->DO3 << main_task->diff_bit1_out; // DO3 = Bit 1
    io_driver->DO2 << main_task->diff_bit2_out; // DO2 = Bit 2
    io_driver->DO1 << main_task->diff_bit3_out; // DO1 = MSB (Bit 3)
}
