# Advanced Feature 2: Multi-Circuit Monitoring

## Relevance & Priority: HIGH
*Is it needed?* **YES.** Knowing the total power consumption of the house is useful, but it doesn't tell you *where* the power is going. By monitoring individual circuits (e.g., HVAC, Kitchen, Lighting), homeowners can pinpoint "energy vampires" and optimize specific habits. It upgrades the system to a commercial-grade auditing tool.

## Overview
Using a standard ESP32 internal ADC for multiple CT sensors is inaccurate due to electrical noise and non-linear behavior. Instead, we use the **ADS1115**, an external 16-bit Analog-to-Digital Converter that communicates via I2C. The ADS1115 has 4 channels, allowing us to accurately monitor 4 independent AC circuits (using 4 SCT-013 sensors) simultaneously with a single microcontroller.

## Bill of Materials (Additions)
| Component | Role in Circuit |
| :--- | :--- |
| **ADS1115 16-Bit ADC** | High-precision ADC. Converts the analog signals from the CT sensors into highly accurate digital values for the ESP32. |
| **SCT-013-030 (x4)** | Current Transformers to clamp onto 4 different breaker lines. |
| **Bias Circuit Components** | 2x 10kΩ resistors and 1x 10µF capacitor for *each* CT sensor to offset the AC wave to 2.5V. |

## Pin Connection Map
| ADS1115 Pin | ESP32 Pin | Note |
| :--- | :--- | :--- |
| VDD | 3.3V | Power |
| GND | GND | Common Ground |
| SCL | GPIO 22 | I2C Clock |
| SDA | GPIO 21 | I2C Data |
| A0 | Sensor 1 Bias Pt | Line 1 Current |
| A1 | Sensor 2 Bias Pt | Line 2 Current |
| A2 | Sensor 3 Bias Pt | Line 3 Current |
| A3 | Sensor 4 Bias Pt | Line 4 Current |

## Implementation Notes
Because the standard `EmonLib` is hardcoded to use Arduino/ESP32 internal ADCs, we implement a custom integration to read values from the ADS1115 via the `Adafruit_ADS1015` library to calculate RMS limits.

## Firmware
Code is provided in [`src/multi_circuit.ino`](./src/multi_circuit.ino).
