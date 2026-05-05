/*
 * Smart Energy Monitoring - Baseline
 * 
 * Required Libraries:
 * - EmonLib: https://github.com/openenergymonitor/EmonLib
 * - LiquidCrystal I2C: https://github.com/johnrickman/LiquidCrystal_I2C
 */

#include "EmonLib.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Create an instance of the Energy Monitor
EnergyMonitor emon1;

// Initialize the LCD (I2C address 0x27 is common, may be 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin Definitions
const int VOLTAGE_PIN = A0;
const int CURRENT_PIN = A1;

// Calibration Constants
// Voltage: Depending on ZMPT101B potentiometer setting. Adjust against a multimeter.
const float VOLTAGE_CALIBRATION = 234.26; 
// Current: For SCT-013-030 (30A/1V), calibration is usually 30.
const float CURRENT_CALIBRATION = 30.0;

void setup() {
  Serial.begin(115200);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Energy Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  // Initialize EmonLib
  // voltage(pin, calibration, phase_shift)
  emon1.voltage(VOLTAGE_PIN, VOLTAGE_CALIBRATION, 1.7);
  // current(pin, calibration)
  emon1.current(CURRENT_PIN, CURRENT_CALIBRATION);
  
  delay(2000);
  lcd.clear();
}

void loop() {
  // Calculate all parameters. 
  // 20 zero-crossings corresponds to ~200ms at 50Hz
  emon1.calcVI(20, 2000); 

  float realPower       = emon1.realPower;        // Watts
  float apparentPower   = emon1.apparentPower;    // VA
  float powerFactor     = emon1.powerFactor;
  float supplyVoltage   = emon1.Vrms;             // Volts
  float Irms            = emon1.Irms;             // Amps

  // Print to Serial Monitor
  Serial.print("Vrms: "); Serial.print(supplyVoltage); Serial.print("V\t");
  Serial.print("Irms: "); Serial.print(Irms); Serial.print("A\t");
  Serial.print("Power: "); Serial.print(realPower); Serial.print("W\t");
  Serial.print("PF: "); Serial.println(powerFactor);

  // Update LCD
  // Line 1: V & I
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(supplyVoltage, 1); // 1 decimal place
  lcd.print(" I:");
  lcd.print(Irms, 2);          // 2 decimal places
  lcd.print("   ");            // Clear trailing chars

  // Line 2: Real Power
  lcd.setCursor(0, 1);
  lcd.print("Pwr: ");
  lcd.print(realPower, 1);
  lcd.print(" W       ");    // Clear trailing chars

  delay(1000);
}
