#include <Arduino.h>
#include "./RotaryEncoder/RotaryEncoder.h"

uint8_t button = D2;
uint8_t dt = D1;
uint8_t clk = D0;

RotaryEncoder rotaryEncoder = RotaryEncoder(button, dt, clk);

void setup()
{
  Serial.begin(115200);

  Serial.println("Setup Complete");
}

void loop()
{
  rotaryEncoder.tick();
}