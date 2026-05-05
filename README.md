# Smart Energy Monitoring System for Smart Homes

## 1. Project Overview & Working Principle

The Smart Energy Monitoring System is an embedded solution designed to measure, analyze, and report AC electrical consumption in real-time. 

### Working Principle
Measuring AC power accurately requires capturing both the instantaneous voltage and instantaneous current at a high sampling rate to calculate true power, rather than just apparent power.
1. **Current Sensing:** Uses a Non-Invasive Current Transformer (CT). The alternating current in the live wire induces a proportional, smaller alternating current in the sensor's coil without requiring direct electrical contact.
2. **Voltage Sensing:** A step-down transformer or a module like the ZMPT101B is used to safely step down mains AC voltage to a low-voltage analog signal.
3. **Signal Conditioning:** Because microcontrollers (like Arduino/ESP32) cannot read negative voltages, the AC sine waves are offset using a DC bias circuit (typically to VCC/2) so the entire waveform is positive.
4. **Digital Signal Processing (DSP):** The microcontroller rapidly samples these analog signals. By multiplying instantaneous voltage by instantaneous current over time, we derive **Real Power (Watts)**. Root Mean Square (RMS) calculations provide **Vrms** and **Irms**. The ratio of Real to Apparent power gives the **Power Factor**.

## 3. Extended Features

Once the core system is running, consider implementing these advanced features:

1. **Over-Current & Anomaly Alerts:** Implement logic to detect sudden spikes in power consumption, triggering an interrupt or sending a push notification to warn of potential short circuits or malfunctioning appliances.
2. **Appliance Disaggregation (NILM):** Apply machine learning at the edge (TinyML) or in the cloud to identify the "signatures" of different appliances (e.g., refrigerator vs. HVAC) based on their startup transients and power draw.
3. **Automated Load Shedding:** Integrate relays to automatically disconnect non-essential loads when total power consumption exceeds a defined threshold or when transitioning to backup battery/solar power.

## Project Structure

This project is divided into distinct implementation variations to keep the code modular and easy to digest:

*   [`/baseline`](./baseline/) - Standalone Arduino-based monitor using discrete sensors and a local LCD.
*   [`/iot_cloud`](./iot_cloud/) - ESP32-based advanced monitor using the dedicated PZEM-004T DSP module for cloud integration via Blynk/MQTT.

### Advanced Features
We have also implemented dedicated sub-modules for critical "Smart Home" upgrades. These transform the project from a simple "meter" to an active management system:
*   [`/advanced_features/1_smart_load_shedding`](./advanced_features/1_smart_load_shedding/) - Automatically disconnect heavy loads (via SSR) during power spikes to prevent breaker trips.
*   [`/advanced_features/2_multi_circuit_monitoring`](./advanced_features/2_multi_circuit_monitoring/) - Use an ADS1115 external ADC to accurately monitor up to 4 different household circuits simultaneously.
