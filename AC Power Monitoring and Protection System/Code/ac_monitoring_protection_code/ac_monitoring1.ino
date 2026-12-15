#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <PZEM004Tv30.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// PZEM communication
// Arduino D10 = RX
// Arduino D11 = TX
SoftwareSerial pzemSerial(10, 11);
PZEM004Tv30 pzem(pzemSerial);

// Pin assignments
const int relayPin = 7;
const int buzzerPin = 8;
const int greenLED = 5;
const int redLED = 6;
const int resetButton = 4;

// Overload threshold
const float TRIP_CURRENT_A = 10.0;

// Most relay modules are active LOW.
// Change these if your relay behaves differently.
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

// System state
bool tripped = true;
bool startupComplete = false;
bool previousButtonState = HIGH;

unsigned long lastReadTime = 0;
const unsigned long readInterval = 500;

float voltage = 0;
float current = 0;
float power = 0;

bool sensorValid = false;

void switchRelay(bool state) {
  digitalWrite(relayPin, state ? RELAY_ON : RELAY_OFF);
}

void tripSystem() {
  tripped = true;
  switchRelay(false);

  digitalWrite(buzzerPin, HIGH);
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, HIGH);
}

void normalSystem() {
  tripped = false;
  switchRelay(true);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(greenLED, HIGH);
  digitalWrite(redLED, LOW);
}

void setup() {

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  pinMode(resetButton, INPUT_PULLUP);

  // Keep relay OFF during startup
  switchRelay(false);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, HIGH);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Load");
  lcd.setCursor(0, 1);
  lcd.print("Protection");
  delay(2000);

  lcd.clear();
  lcd.print("SYSTEM STARTING");
  lcd.setCursor(0, 1);
  lcd.print("Checking Sensor");
}

void loop() {

  // Read PZEM every 500 milliseconds
  if (millis() - lastReadTime >= readInterval) {

    lastReadTime = millis();

    voltage = pzem.voltage();
    current = pzem.current();
    power = pzem.power();

    // Check communication
    sensorValid =
      !isnan(voltage) &&
      !isnan(current) &&
      !isnan(power);

    if (!sensorValid) {
      if (startupComplete) {
      tripSystem();
    }
    }

    // first succeful reading after startup
    else if(!startupComplete) {
      startupComplete = true;
      if (current < TRIP_CURRENT_A) {
        normalSystem();
      } else{
        tripSystem();
      }
      //overcurrent detection
       } else if (current >= TRIP_CURRENT_A && !tripped) {
        tripSystem();
       

    }
    

    // Display readings
    lcd.setCursor(0, 0);

    if (sensorValid) {
      lcd.print("V:");
      lcd.print(voltage, 1);
      lcd.print(" I:");
      lcd.print(current, 2);
      lcd.print("A  ");
    } else {
      lcd.print("PZEM ERROR     ");
    }

    lcd.setCursor(0, 1);

    if (tripped) {
      lcd.print("TRIPPED        ");
    } else {
      lcd.print("Power:");
      lcd.print(power, 0);
      lcd.print("W     ");
    }
  }

  // Reset button detection
  bool buttonState = digitalRead(resetButton);

  if (previousButtonState == HIGH &&
      buttonState == LOW) {

    delay(40); // Simple button debounce

    if (digitalRead(resetButton) == LOW) {

      // Only reset if sensor works and current
      // is below the trip threshold
      if (sensorValid && current < TRIP_CURRENT_A) {
        normalSystem();
      }
    }
  }

  previousButtonState = buttonState;
}
