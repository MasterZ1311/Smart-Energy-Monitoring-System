/*
 * Smart Energy Monitoring - Multi-Circuit Monitoring via ADS1115
 * 
 * Required Libraries:
 * - Adafruit ADS1X15: https://github.com/adafruit/Adafruit_ADS1X15
 */

#include <Wire.h>
#include <Adafruit_ADS1X15.h>

// Initialize the 16-bit ADC
Adafruit_ADS1115 ads;

// Calibration factor (depends on CT sensor and burden resistor)
// For SCT-013-030 (30A/1V) and ADS1115 at +/- 4.096V gain
const float CURRENT_CALIBRATION = 30.0; 

// Assumed stable mains voltage for simplification, 
// or read Vrms from a central ZMPT101B sensor.
const float ASSUMED_VOLTAGE = 230.0; 

void setup(void) {
    Serial.begin(115200);
    
    // Gain of ONE: +/- 4.096V (Standard for 3.3V/5V logic with 2.5V bias)
    // 1 bit = 0.125mV
    ads.setGain(GAIN_ONE);
    
    if (!ads.begin()) {
        Serial.println("Failed to initialize ADS1115.");
        while (1);
    }
    Serial.println("ADS1115 initialized. Monitoring 4 circuits...");
}

// Function to calculate Irms from a specific ADS channel
float getIrms(uint8_t channel, int samples = 200) {
    double sumSq = 0;
    int maxVal = 0;
    int minVal = 65535;
    
    // Approximate 2.5V bias in ADC ticks (for 4.096V range, 2.5V is ~20000)
    // Dynamic DC offset tracking is used to zero the wave.
    int offset = 20000; 

    for (int i = 0; i < samples; i++) {
        int16_t adc0 = ads.readADC_SingleEnded(channel);
        
        // Find min/max to establish dynamic offset (center point)
        if(adc0 > maxVal) maxVal = adc0;
        if(adc0 < minVal) minVal = adc0;
        
        offset = minVal + ((maxVal - minVal) / 2);
        
        // Remove DC bias
        double filtered = adc0 - offset;
        
        // Square and sum
        sumSq += (filtered * filtered);
    }

    // Root Mean Square
    double rms = sqrt(sumSq / samples);
    
    // Convert ADC ticks to Volts (0.125mV per tick for GAIN_ONE)
    double rms_volts = (rms * 0.125) / 1000.0;
    
    // Convert Volts to Amps
    float Irms = rms_volts * CURRENT_CALIBRATION;
    
    return Irms;
}

void loop(void) {
    // Read all 4 channels
    float i1 = getIrms(0);
    float i2 = getIrms(1);
    float i3 = getIrms(2);
    float i4 = getIrms(3);

    Serial.println("---- Circuit Power Summary ----");
    Serial.printf("Circuit 1 (HVAC):     %.2f A | %.0f W\n", i1, i1 * ASSUMED_VOLTAGE);
    Serial.printf("Circuit 2 (Kitchen):  %.2f A | %.0f W\n", i2, i2 * ASSUMED_VOLTAGE);
    Serial.printf("Circuit 3 (Lighting): %.2f A | %.0f W\n", i3, i3 * ASSUMED_VOLTAGE);
    Serial.printf("Circuit 4 (Outlets):  %.2f A | %.0f W\n", i4, i4 * ASSUMED_VOLTAGE);
    Serial.println("-------------------------------");
    
    delay(2000);
}
