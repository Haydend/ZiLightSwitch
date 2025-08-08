#include <Arduino.h>
#include "./RotaryEncoder/RotaryEncoder.h"

uint8_t button = D2;
uint8_t dt = D1;
uint8_t clk = D0;

void onButtonPress();
void onButtonRelease();
void onRotateCW();
void onRotateCCW();

RotaryEncoder rotaryEncoder = RotaryEncoder(button, dt, clk, onButtonPress, onButtonRelease, onRotateCW, onRotateCCW);

void setup()
{
  Serial.begin(115200);

  Serial.println("Setup Complete");
}

void loop()
{
  rotaryEncoder.tick();
}

void onButtonPress()
{
  Serial.println("Button Pressed");
}

void onButtonRelease()
{
  Serial.println("Button Release");
}

void onRotateCW()
{
  Serial.println("Rotate Clockwise");
}

void onRotateCCW()
{
  Serial.println("Rotate CounterClockwise");
}