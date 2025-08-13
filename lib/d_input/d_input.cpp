#include "d_input.h"

namespace Input
{

  DigitalInput::DigitalInput(hardwareAbstraction::Hal_IF &hal, uint8_t pin) : _hal(hal), _pin(pin) {}

  void DigitalInput::initialize()
  {
    _lastValue = _hal.digitalRead(_pin);
    _lastChange = _hal.millis();

    std::function<void()> tickWrapper = [this]()
    {
      this->tick();
    };
    _hal.attachInterrupt(_pin, tickWrapper, CHANGE);
  }

  void DigitalInput::registerOnChangeCallback(std::function<void(bool)> onChange)
  {
    _onChange = onChange;
  }

  void DigitalInput::tick()
  {
    // Debounce, by only accepting changes 10 milliseconds after the last change
    if (_lastChange - _hal.millis() > 10)
    {
      bool latestValue = _hal.digitalRead(_pin);
      if (latestValue != _lastValue)
      {
        _onChange(latestValue);
        _lastValue = latestValue;
        _lastChange = _hal.millis();
      }
    }
  }

  bool DigitalInput::currentValue()
  {
    return _lastValue;
  }

}
