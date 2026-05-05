/*
 * Smart Energy Monitoring - Smart Load Shedding
 * 
 * Required Libraries:
 * - PZEM004Tv30: https://github.com/mandulaj/PZEM-004T-v30
 */

#include <PZEM004Tv30.h>

// Pin Definitions
const int RX_PIN = 16;
const int TX_PIN = 17;
const int RELAY_PIN = 25; // Connect to SSR control pin

// Thresholds (Watts)
const float MAX_POWER_THRESHOLD = 3000.0; 
const float SAFE_POWER_THRESHOLD = 2000.0;

// Timing to prevent rapid toggling
unsigned long overPowerStartTime = 0;
unsigned long safePowerStartTime = 0;
const unsigned long OVER_POWER_DELAY = 5000;  // 5 seconds
const unsigned long SAFE_POWER_DELAY = 30000; // 30 seconds

bool loadIsActive = true;

// Initialize PZEM on ESP32 Hardware Serial 2
PZEM004Tv30 pzem(Serial2, RX_PIN, TX_PIN);

void setup() {
    Serial.begin(115200);
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, HIGH); // Assuming HIGH = Relay ON (Load powered)
    Serial.println("Smart Load Shedding System Initialized.");
}

void loop() {
    float currentPower = pzem.power();
    
    if (isnan(currentPower)) {
        Serial.println("Error reading PZEM");
        delay(1000);
        return;
    }

    Serial.printf("Total Power: %.1f W | Load Status: %s\n", 
                  currentPower, loadIsActive ? "ON" : "OFF");

    // Logic to turn OFF load (Shedding)
    if (currentPower > MAX_POWER_THRESHOLD && loadIsActive) {
        if (overPowerStartTime == 0) overPowerStartTime = millis();
        
        if (millis() - overPowerStartTime > OVER_POWER_DELAY) {
            Serial.println("CRITICAL: Power threshold exceeded. SHEDDING LOAD.");
            digitalWrite(RELAY_PIN, LOW); // Turn off heavy load
            loadIsActive = false;
            overPowerStartTime = 0; // Reset timer
        }
    } else {
        overPowerStartTime = 0; // Reset if power dips back below threshold
    }

    // Logic to turn ON load (Restoring)
    if (currentPower < SAFE_POWER_THRESHOLD && !loadIsActive) {
        if (safePowerStartTime == 0) safePowerStartTime = millis();
        
        if (millis() - safePowerStartTime > SAFE_POWER_DELAY) {
            Serial.println("SAFE: Power levels stable. RESTORING LOAD.");
            digitalWrite(RELAY_PIN, HIGH); // Turn on heavy load
            loadIsActive = true;
            safePowerStartTime = 0; // Reset timer
        }
    } else {
        safePowerStartTime = 0; // Reset if power spikes before delay finishes
    }

    delay(1000);
}
