#include "RotaryEncoder.h"

namespace RotaryEncoder
{

  RotaryEncoder::RotaryEncoder(hardwareAbstraction::Hal_IF &hal, int encClick, int encA, int encB, std::function<void(Event)> onEvent) : _hal(hal)
  {
    _encClick = encClick;
    _encA = encA;
    _encB = encB;

    _encAChangeCount = 0;
    _encBChangeCount = 0;

    _onEvent = onEvent;
  }

  void RotaryEncoder::initialize()
  {
    _encClickValue = HIGH;
    _encAValue = _hal.digitalRead(_encA);
    _encBValue = _hal.digitalRead(_encB);
  }

  void RotaryEncoder::tick()
  {

    bool newBtnValue = _hal.digitalRead(_encClick);
    if (newBtnValue != _encClickValue)
    { // Push button pressed
      // delay(100); // Key debounce handling
      _encClickValue = newBtnValue;

      if (newBtnValue == LOW)
      {
        _onEvent(BUTTON_PRESSED);
      }
      else
      {
        _onEvent(BUTTON_RELEASED);
      }
    }

    // Check for rotate change
    bool newEncAValue = _hal.digitalRead(_encA);
    bool newEncBValue = _hal.digitalRead(_encB);
    if (newEncAValue != _encAValue)
    {
      _encAChangeCount += 1;

      if (_encAChangeCount > 10)
      {
        // Debounce input by waiting for over 10 loops with input changed before confirming
        _encAValue = newEncAValue;
        _encAChangeCount = 0;

        if (_encAValue != _encBValue)
        {
          _onEvent(ROTATE_CCW);
        }
      }
    }

    if (newEncBValue != _encBValue)
    {
      _encBChangeCount += 1;

      if (_encBChangeCount > 10)
      {
        // Debounce input by waiting for over 10 loops with input changed before confirming
        _encBValue = newEncBValue;
        _encBChangeCount = 0;

        if (_encAValue != _encBValue)
        {
          _onEvent(ROTATE_CW);
        }
      }
    }
  }

}