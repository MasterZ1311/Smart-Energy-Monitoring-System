/*
 * Smart Energy Monitoring - Cloud/IoT (Blynk)
 * 
 * Required Libraries:
 * - PZEM004Tv30: https://github.com/mandulaj/PZEM-004T-v30
 * - Blynk: https://github.com/blynkkk/blynk-library
 */

// Include WiFi and Blynk libraries
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Energy Monitor"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <PZEM004Tv30.h>

// WiFi Credentials
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// Initialize PZEM on ESP32 Hardware Serial 2
// RX Pin: 16, TX Pin: 17
PZEM004Tv30 pzem(Serial2, 16, 17);

// Blynk Timer
BlynkTimer timer;

// Function to read PZEM data and push to Blynk
void sendEnergyData() {
    float voltage = pzem.voltage();
    float current = pzem.current();
    float power = pzem.power();
    float energy = pzem.energy();
    float frequency = pzem.frequency();
    float pf = pzem.pf();

    // Check if data is valid
    if(isnan(voltage)) {
        Serial.println("Error reading voltage from PZEM");
        return; // Skip this cycle if reading failed
    }

    // Print to Serial for debugging
    Serial.printf("V: %.1f V | I: %.3f A | P: %.1f W | E: %.3f kWh | PF: %.2f\n", 
                  voltage, current, power, energy, pf);

    // Send data to Blynk Virtual Pins
    Blynk.virtualWrite(V0, voltage);   // Virtual Pin V0 for Voltage
    Blynk.virtualWrite(V1, current);   // Virtual Pin V1 for Current
    Blynk.virtualWrite(V2, power);     // Virtual Pin V2 for Real Power
    Blynk.virtualWrite(V3, energy);    // Virtual Pin V3 for Cumulative Energy
    Blynk.virtualWrite(V4, pf);        // Virtual Pin V4 for Power Factor
}

void setup() {
    Serial.begin(115200);
    
    Serial.println("Connecting to WiFi/Blynk...");
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

    // Setup timer to send data every 2 seconds (2000 ms)
    // Avoid sending data in the void loop() to prevent spamming the cloud server
    timer.setInterval(2000L, sendEnergyData);
}

void loop() {
    Blynk.run();
    timer.run();
}
