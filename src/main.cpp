#include <Arduino.h>
#include <Joystick.h>

int POTENTIOMETER_PIN = A1;

void setup() {
  Serial.begin(9600);
  Serial.println("Setup complete");
  Joystick.begin();
}

void loop() {
  int value = analogRead(POTENTIOMETER_PIN);
  Serial.print("Value = ");
  Serial.println(value);
  delay(100);
}