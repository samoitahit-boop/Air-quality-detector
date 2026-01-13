#include <LiquidCrystal.h>

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

int buzzerPin = 8;     // Piezo buzzer
int analogPin = A0;   // Air quality sensor
int sensorValue = 0;

void setup() {
  pinMode(analogPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("What is the air");
  lcd.setCursor(0, 1);
  lcd.print("quality today?");

  Serial.begin(9600);
  delay(2500);
  lcd.clear();
}

void loop() {
  sensorValue = analogRead(analogPin);

  Serial.print("Air Quality in PPM = ");
  Serial.println(sensorValue);

  // First line
  lcd.setCursor(0, 0);
  lcd.print("Air Quality:    ");
  lcd.setCursor(13, 0);
  lcd.print(sensorValue);

  // Second line
  lcd.setCursor(0, 1);

  if (sensorValue <= 100) {
    lcd.print("Fresh Air       ");
    noTone(buzzerPin);        // No sound
  }
  else if (sensorValue <= 250) {
    lcd.print("Poor Air        ");
    noTone(buzzerPin);        // No sound
  }
  else {
    lcd.print("Danger!Harsh air quality!  ");
    tone(buzzerPin, 250);    // Beep at 250 Hz
  }

  delay(1500);   // Update every 1.5 seconds
}




