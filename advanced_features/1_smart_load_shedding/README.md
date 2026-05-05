# Advanced Feature 1: Smart Load Shedding

## Relevance & Priority: HIGH
*Is it needed?* **YES.** Monitoring energy is passive; managing energy is active. Load shedding transforms the system from a simple "meter" into an active "Energy Management System". If total consumption nears the main breaker's trip limit, or if electricity prices spike during Time-of-Use (ToU) billing, the system can automatically disconnect heavy, non-essential loads (like a water heater or EV charger) to save money and prevent hardware tripping.

## Overview
This extension builds upon the ESP32 + PZEM-004T architecture. We add a Solid State Relay (SSR) to control a heavy appliance. The ESP32 logic continuously evaluates total power consumption. If it exceeds a defined threshold (e.g., 3000W) for a set duration, it triggers the relay to cut power to the secondary load.

## Bill of Materials (Additions)
| Component | Role in Circuit |
| :--- | :--- |
| **Solid State Relay (SSR) (e.g., SSR-40 DA)** | A high-power, silent relay with no moving parts capable of safely switching heavy AC loads (up to 40A depending on the model). |
| **NPN Transistor (2N2222) & 1k Resistor** | Acts as a driver switch. The ESP32's 3.3V GPIO might not supply enough current/voltage to reliably trigger all SSRs directly. |

## Pin Connection Map
| Component Pin | ESP32 Pin / Destination | Note |
| :--- | :--- | :--- |
| SSR DC+ (Pin 3) | ESP32 GPIO 25 | Control Signal (via transistor driver if needed) |
| SSR DC- (Pin 4) | ESP32 GND | |
| SSR AC (Pin 1) | AC Live (Main) | Source power |
| SSR AC (Pin 2) | AC Live (Load) | To appliance |

## How It Works (The Logic)
1. The ESP32 reads total power via the PZEM-004T.
2. A sliding window or timer is used to prevent the relay from toggling rapidly during brief power spikes (like a fridge compressor starting).
3. If `power > MAX_THRESHOLD` for more than 5 seconds, the relay turns OFF.
4. If `power < SAFE_THRESHOLD` for more than 30 seconds, the relay is allowed to turn back ON.

## Firmware
Code is provided in [`src/load_shedding.ino`](./src/load_shedding.ino).
