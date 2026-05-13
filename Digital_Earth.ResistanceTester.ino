#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
int currentPin = A0;
int voltagePin = A1;

int blueLED = 7;
int redLED = 8;

// Constants
float offsetVoltage = 2500.0;   // mV
float sensitivity = 185.0;      // mV/A (ACS712 5A)

int samples = 50;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(blueLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  float totalCurrent = 0;
  float totalVoltage = 0;
  //Avg Looping
  for(int j = 0; j < 5; j++) {

    float sumCurrent = 0;
    float sumVoltage = 0;

    for(int i = 0; i < samples; i++) {

      int adcCurrent = analogRead(currentPin);
      int adcVoltage = analogRead(voltagePin);

      float current_mV = (adcCurrent / 1023.0) * 5000;
      float voltage_mV = (adcVoltage / 1023.0) * 5000;

      float currentSignal = current_mV - offsetVoltage;
      float voltageSignal = voltage_mV - offsetVoltage;

      sumCurrent += currentSignal * currentSignal;
      sumVoltage += voltageSignal * voltageSignal;

      delay(2);
    }

    float rmsCurrent = sqrt(sumCurrent / samples);
    float rmsVoltage = sqrt(sumVoltage / samples);

    totalCurrent += rmsCurrent;
    totalVoltage += rmsVoltage;
  }

  //Final Avg.

  float avgCurrent_mV = totalCurrent / 5;
  float avgVoltage_mV = totalVoltage / 5;

  float current_A = avgCurrent_mV / sensitivity;
  float voltage_V = avgVoltage_mV / 1000.0;

  float resistance = 0;

  if(current_A > 0.001) {
    resistance = voltage_V / current_A;
  }

  //Logic -Led

  if(resistance < 50) {
    digitalWrite(blueLED, HIGH);
    digitalWrite(redLED, LOW);
  }
  else {
    digitalWrite(blueLED, LOW);
    digitalWrite(redLED, HIGH);
  }

  //LCD

  // Screen 1: Current & Voltage
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("I:");
  lcd.print(current_A,2);
  lcd.print("A");

  lcd.setCursor(0,1);
  lcd.print("V:");
  lcd.print(voltage_V,2);
  lcd.print("V");

  delay(1200);

  // Screen 2: Resistance & Condition
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("R:");
  lcd.print(resistance,1);
  lcd.print(" Ohm");

  lcd.setCursor(0,1);

  if(resistance < 50)
    lcd.print("Good Soil");
  else if(resistance < 200)
    lcd.print("Moderate Soil");
  else
    lcd.print("Poor Soil");

  delay(1200);

  // Serial Debug
  Serial.print("I: ");
  Serial.print(current_A);
  Serial.print(" A  V: ");
  Serial.print(voltage_V);
  Serial.print(" V  R: ");
  Serial.println(resistance);
}
