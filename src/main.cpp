#include <Arduino.h>
#include "Zigbee.h"

#include "hal.h"
#include "RotaryEncoder.h"
#include "d_input.h"
#include "zbBetterDimmerSwitch.h"
#include "BrightnessHandler.h"
#include "ColourTempHandler.h"

#define SWITCH_ENDPOINT_NUMBER 5

uint8_t encClickPin = D2;
uint8_t encAPin = D1;
uint8_t encBPin = D0;

void onRotaryEncoderEvent(RotaryEncoder::Event);

hardwareAbstraction::Hal hal = hardwareAbstraction::Hal();

Input::DigitalInput encClickInput = Input::DigitalInput(hal, encClickPin);
Input::DigitalInput encAInput = Input::DigitalInput(hal, encAPin);
Input::DigitalInput encBInput = Input::DigitalInput(hal, encBPin);

RotaryEncoder::RotaryEncoder rotaryEncoder = RotaryEncoder::RotaryEncoder(encClickInput, encAInput, encBInput, onRotaryEncoderEvent);

ZbBetterDimmerSwitch zbSwitch = ZbBetterDimmerSwitch(SWITCH_ENDPOINT_NUMBER);

StepHandler brightnessHandler = BrightnessHandler(hal, zbSwitch, 13);
StepHandler colourTempHandler = ColourTempHandler(hal, zbSwitch, 13);

void setup()
{
  Serial.begin(115200);

  pinMode(encClickPin, INPUT_PULLUP);
  pinMode(encAPin, INPUT_PULLUP);
  pinMode(encBPin, INPUT_PULLUP);

  rotaryEncoder.initialize();

  zbSwitch.setManufacturerAndModel("Espressif", "ZigbeeSwitch");
  zbSwitch.allowMultipleBinding(true);

  Zigbee.addEndpoint(&zbSwitch);

  if (!Zigbee.begin())
  {
    Serial.println("Zigbee failed to start!");
    Serial.println("Rebooting...");
    ESP.restart();
  }
  Serial.println("Connecting to network");
  while (!Zigbee.connected())
  {
    Serial.print(".");
    delay(100);
  }
  Serial.println();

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
    zbSwitch.lightToggle();
  }

  buttonPressed = false;
}

void onRotateCW()
{
  rotateSincePressed = true;

  if (buttonPressed)
  {
    colourTempHandler.Up();
    Serial.println("Colour Temperature Up");
  }
  else
  {
    brightnessHandler.Up();
    Serial.println("Brightness Up");
  }
}

void onRotateCCW()
{
  rotateSincePressed = true;

  if (buttonPressed)
  {
    colourTempHandler.Down();
    Serial.println("Colour Temperature Down");
  }
  else
  {
    brightnessHandler.Down();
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