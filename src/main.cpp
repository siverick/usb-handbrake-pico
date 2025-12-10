#include <Arduino.h>
#include <Joystick.h>

constexpr int POTENTIOMETER_PIN = A1;

/* CONST DEFINITIONS */
constexpr long DEADZONE_LOW_RAW = 100;
constexpr long DEADZONE_HIGH_RAW = 1000;
constexpr long DEADZONE_RANGE_RAW = (DEADZONE_HIGH_RAW - DEADZONE_LOW_RAW);
constexpr long MIN_OUTPUT = 0;
constexpr long MAX_OUTPUT = 1000;

/* FUNCTION DECLARATIONS */
long HandbrakeReadout(); 

void setup() {
  Serial.begin(9600);
  Joystick.begin();
  analogReadResolution(10);
}

unsigned long timestamp = millis();

void loop() {
  if (millis() - timestamp > 10)  // Refresh rate 100 Hz
  {
    timestamp = millis();
    long handbrake_value = HandbrakeReadout();
    Serial.print("ADC = ");
    Serial.println(handbrake_value);
    Joystick.Zrotate(handbrake_value);
  }
}

/* FUNCTION DEFINITIONS */

/// @brief Returns handbrake value between MIN_OUTPUT and MAX_OUTPUT
///        regardless of set deadzones. Use DEADZONE constants to
///        set deadzones in RAW adc values.
/// @return Long value of handbrake position.
long HandbrakeReadout()
{
    long value = analogRead(POTENTIOMETER_PIN);
    
    // Deadzone + smooth transition between
    if (value < DEADZONE_LOW_RAW)
    {
      value = MIN_OUTPUT;
    }
    else if (value > DEADZONE_HIGH_RAW)
    {
      value = MAX_OUTPUT;
    }
    else
    {
      // value = (value - LOW) / (DeadZoneRange) * MAX_OUTPUT;
      value = (value - DEADZONE_LOW_RAW) * MAX_OUTPUT;
      value = value / DEADZONE_RANGE_RAW;
    }

    return value;
}