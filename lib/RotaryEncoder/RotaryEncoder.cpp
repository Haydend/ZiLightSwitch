#include "RotaryEncoder.h"

RotaryEncoder::RotaryEncoder(hardwareAbstraction::Hal_IF &hal, int button, int pin1, int pin2, std::function<void(void)> onButtonPress, std::function<void(void)> onButtonRelease, std::function<void(void)> onRotateCW, std::function<void(void)> onRotateCCW) : _hal(hal)
{
  _button = button;
  _pin1 = pin1;
  _pin2 = pin2;

  _pin1ChangeCount = 0;
  _pin2ChangeCount = 0;

  _onButtonPress = onButtonPress;
  _onButtonRelease = onButtonRelease;
  _onRotateCW = onRotateCW;
  _onRotateCCW = onRotateCCW;
}

void RotaryEncoder::initialize()
{
  _buttonValue = HIGH;
  _pin1Value = _hal.digitalRead(_pin1);
  _pin2Value = _hal.digitalRead(_pin2);
}

void RotaryEncoder::tick()
{

  bool newBtnValue = _hal.digitalRead(_button);
  if (newBtnValue != _buttonValue)
  { // Push button pressed
    // delay(100); // Key debounce handling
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
  bool newDtValue = _hal.digitalRead(_pin1);
  bool newClkValue = _hal.digitalRead(_pin2);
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