# Baseline Variation: Standalone Energy Monitor

This variation utilizes an Arduino Uno to perform the analog sampling and DSP calculations locally. It uses the `EmonLib` library to calculate RMS voltage, RMS current, and True Power, displaying the metrics on a local I2C LCD.

## Bill of Materials (BOM)

| Component | Role in Circuit |
| :--- | :--- |
| **Arduino Uno R3** | Core processing unit. Samples analog signals and calculates power metrics. |
| **SCT-013-030 (30A/1V)** | Current Transformer. Clamps onto the AC live wire to measure current. (The -030 version has a built-in burden resistor). |
| **ZMPT101B Module** | AC Voltage sensor. Steps down and offsets the mains voltage to a safe analog level (0-5V). |
| **16x2 I2C LCD** | Local user interface to display Voltage, Current, and Power. |
| **10kΩ Resistors (x2)** | Creates a voltage divider to provide a 2.5V DC bias for the SCT-013 sensor. |
| **10µF Capacitor** | Bypass capacitor to stabilize the 2.5V DC bias network. |

## Pin Connection Map

### I2C LCD Display
| LCD Pin | Arduino Uno Pin | Note |
| :--- | :--- | :--- |
| VCC | 5V | |
| GND | GND | |
| SDA | A4 | I2C Data |
| SCL | A5 | I2C Clock |

### ZMPT101B (Voltage Sensor)
| ZMPT101B Pin | Arduino Uno Pin | Note |
| :--- | :--- | :--- |
| VCC | 5V | |
| GND | GND | |
| OUT | A0 | Analog Voltage Signal |

### SCT-013-030 (Current Sensor + Bias Circuit)
*Note: The SCT-013 requires a bias circuit because the Arduino cannot read negative voltages.*
1. Connect two 10kΩ resistors in series between `5V` and `GND`. The middle point is 2.5V.
2. Connect a 10µF capacitor between the 2.5V point and `GND`.
3. Connect one wire of the SCT-013 to the 2.5V point.
4. Connect the other wire of the SCT-013 to Arduino `A1`.

## Firmware

The source code is located in [`src/baseline_energy_monitor.ino`](./src/baseline_energy_monitor.ino).
