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

bool buttonPressed = false;
bool rotateSincePressed = false;
void onButtonPress()
{
  buttonPressed = true;
  rotateSincePressed = false;
}

void onButtonRelease()
{
  if (!rotateSincePressed)
  {
    Serial.println("Toggle Light");
  }

  buttonPressed = false;
}

void onRotateCW()
{
  rotateSincePressed = true;

  if (buttonPressed)
  {
    Serial.println("Colour Temperature Up");
  }
  else
  {
    Serial.println("Brightness Up");
  }
}

void onRotateCCW()
{
  rotateSincePressed = true;

  if (buttonPressed)
  {
    Serial.println("Colour Temperature Down");
  }
  else
  {
    Serial.println("Brightness Down");
  }
}