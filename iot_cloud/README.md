# Cloud/IoT Variation: ESP32 with PZEM-004T

This advanced variation uses an ESP32 microcontroller paired with the PZEM-004T v3.0 module. Rather than the ESP32 handling high-speed analog sampling (which is resource-intensive and error-prone on 3.3V ADCs), the PZEM-004T contains a dedicated energy metering IC. The ESP32 simply reads the computed data via Serial (UART) and pushes it to a cloud dashboard (e.g., Blynk).

## Bill of Materials (BOM)

| Component | Role in Circuit |
| :--- | :--- |
| **ESP32 Development Board** | Wi-Fi enabled MCU. Fetches data from PZEM and transmits to the cloud. |
| **PZEM-004T v3.0 Module** | Dedicated AC power monitoring module. Internally handles V, I, W, Energy (kWh), Frequency, and PF calculations. |
| **Split-core CT (Included w/ PZEM)** | Clamps onto the live wire to measure current. |
| **Jumper Wires** | For connecting the PZEM module to the ESP32. |

## Pin Connection Map

### PZEM-004T v3.0 to ESP32
*Warning: The PZEM-004T operates on high voltage AC. Exercise extreme caution. Only the low-voltage TTL side connects to the ESP32.*

| PZEM-004T Pin (TTL Side) | ESP32 Pin | Note |
| :--- | :--- | :--- |
| 5V | VIN (5V) | Powers the optocouplers on the PZEM |
| GND | GND | Common Ground |
| TX | GPIO 16 (RX2) | Hardware Serial 2 RX |
| RX | GPIO 17 (TX2) | Hardware Serial 2 TX |

## Firmware

The source code is located in [`src/cloud_energy_monitor.ino`](./src/cloud_energy_monitor.ino).
