#include <Arduino.h>

#include "hal.h"
#include "RotaryEncoder.h"

uint8_t button = D2;
uint8_t dt = D1;
uint8_t clk = D0;

void onRotaryEncoderEvent(RotaryEncoder::Event);

hardwareAbstraction::Hal hal = hardwareAbstraction::Hal();

RotaryEncoder::RotaryEncoder rotaryEncoder = RotaryEncoder::RotaryEncoder(hal, button, dt, clk, onRotaryEncoderEvent);

void setup()
{
  Serial.begin(115200);

  pinMode(button, INPUT_PULLUP);
  pinMode(dt, INPUT_PULLUP);
  pinMode(clk, INPUT_PULLUP);

  rotaryEncoder.initialize();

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

void onRotaryEncoderEvent(RotaryEncoder::Event event)
{
  if (event == RotaryEncoder::ROTATE_CW)
  {
    onRotateCW();
  }
  else if (event == RotaryEncoder::ROTATE_CCW)
  {
    onRotateCCW();
  }
  else if (event == RotaryEncoder::BUTTON_PRESSED)
  {
    onButtonPress();
  }
  else if (event == RotaryEncoder::BUTTON_RELEASED)
  {
    onButtonRelease();
  }
  else
  {
    Serial.println("ERROR - Unknown event " + event);
  }
}