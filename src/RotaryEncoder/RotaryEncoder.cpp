#include <Arduino.h>
#include "RotaryEncoder.h"

RotaryEncoder::RotaryEncoder(int button, int pin1, int pin2, void onButtonPress(), void onButtonRelease(), void onRotateCW(), void onRotateCCW())
{
  _button = button;
  _pin1 = pin1;
  _pin2 = pin2;

  pinMode(button, INPUT_PULLUP);
  pinMode(pin1, INPUT_PULLUP);
  pinMode(pin2, INPUT_PULLUP);

  _pin1Value = digitalRead(_pin1);
  _pin2Value = digitalRead(_pin2);

  _pin1ChangeCount = 0;
  _pin2ChangeCount = 0;

  _onButtonPress = onButtonPress;
  _onButtonRelease = onButtonRelease;
  _onRotateCW = onRotateCW;
  _onRotateCCW = onRotateCCW;
}

void RotaryEncoder::tick()
{

  bool newBtnValue = digitalRead(_button);
  if (newBtnValue != _buttonValue)
  {             // Push button pressed
    delay(100); // Key debounce handling
    _buttonValue = newBtnValue;

    if (newBtnValue == LOW)
    {
      _onButtonPress();
    }
    else
    {
      _onButtonRelease();
    }
  }

  // Check for dt change
  bool newDtValue = digitalRead(_pin1);
  bool newClkValue = digitalRead(_pin2);
  if (newDtValue != _pin1Value)
  {
    _pin1ChangeCount += 1;

    if (_pin1ChangeCount > 10)
    {
      // Debounce input by waiting for over 10 loops with input changed before confirming
      _pin1Value = newDtValue;
      _pin1ChangeCount = 0;

      if (_pin1Value != _pin2Value)
      {
        _onRotateCCW();
      }
    }
  }

  if (newClkValue != _pin2Value)
  {
    _pin2ChangeCount += 1;

    if (_pin2ChangeCount > 10)
    {
      // Debounce input by waiting for over 10 loops with input changed before confirming
      _pin2Value = newClkValue;
      _pin2ChangeCount = 0;

      if (_pin1Value != _pin2Value)
      {
        _onRotateCW();
      }
    }
  }
}