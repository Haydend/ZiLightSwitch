#ifndef d_input_h
#define d_input_h

#include "hal_if.h"
#include <functional>

namespace Input
{
  class DigitalInput
  {
  public:
    DigitalInput(hardwareAbstraction::Hal_IF &hal, uint8_t pin);

    void initialize();

    void tick();

    void registerOnChangeCallback(std::function<void(bool)> onChange);

    bool currentValue();

  private:
    hardwareAbstraction::Hal_IF &_hal;

    int _pin;

    std::function<void(bool)> _onChange;

    unsigned long _lastChange;
    bool _lastValue;
  };
}

#endif