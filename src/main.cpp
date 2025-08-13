#include <Arduino.h>

#include "hal.h"
#include "RotaryEncoder.h"
#include "d_input.h"

uint8_t encClickPin = D2;
uint8_t encAPin = D1;
uint8_t encBPin = D0;

void onRotaryEncoderEvent(RotaryEncoder::Event);

hardwareAbstraction::Hal hal = hardwareAbstraction::Hal();

Input::DigitalInput encClickInput = Input::DigitalInput(hal, encClickPin);
Input::DigitalInput encAInput = Input::DigitalInput(hal, encAPin);
Input::DigitalInput encBInput = Input::DigitalInput(hal, encBPin);

RotaryEncoder::RotaryEncoder rotaryEncoder = RotaryEncoder::RotaryEncoder(encClickInput, encAInput, encBInput, onRotaryEncoderEvent);

void setup()
{
  Serial.begin(115200);

  pinMode(encClickPin, INPUT_PULLUP);
  pinMode(encAPin, INPUT_PULLUP);
  pinMode(encBPin, INPUT_PULLUP);

  rotaryEncoder.initialize();

  Serial.println("Setup Complete");
}

void loop() {}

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