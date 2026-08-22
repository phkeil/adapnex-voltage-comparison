# Adapnex Dual-Channel Wave Generator & Voltage Difference Indicator

This project builds on the standard [Adapnex WAGO CC100 Getting Started tutorial](https://docs.adapnex.com/adapnex-sdk/latest/getting-started.html). It additionally introduces a second square wave generator, compares the two analog inputs and outputs their absolute rounded difference in binary form using the digital outputs.

## Features

* **Dual-Channel Square Wave Generation:** Modulates two independent digital/analog output pairs based on `analog_voltage_in` (AI1) and `analog_voltage_in_2` (AI2).
* **Voltage Difference Calculation:** Computes the absolute delta between inputs ($|V_1 - V_2|$), clamped to a 0–10 V range and rounded to the nearest integer.
* **4-Bit Binary Encoding:** Converts the rounded voltage difference into binary output states (`diff_bit0_out` through `diff_bit3_out`).
* **Automated Unit Testing:** Includes tests to verify fast blink, slow blink, and binary encoding logic of the voltage comparison.

## Signal Mapping

| Signal | Type | Target / Description |
| :--- | :--- | :--- |
| `switch_in` | Digital In | Enables/disables wave generators (DI1) |
| `analog_voltage_in` | Analog In | Frequency control for Generator 1 (AI1, 0–10 V) |
| `analog_voltage_in_2` | Analog In | Frequency control for Generator 2 (AI2, 0–10 V) |
| `analog_out` | Analog Out | Generator 1 output (AO1) |
| `analog_out_2` | Analog Out | Generator 2 output (AO2) |
| `diff_bit0_out` – `diff_bit3_out` | Digital Out | 4-bit binary output for $\|V_1 - V_2\|$ (LSB to MSB) |

## Build & Test

Same as in the official tutorial.
