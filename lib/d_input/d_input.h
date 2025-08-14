#ifndef d_input_h
#define d_input_h

#include "hal_if.h"
#include <functional>

namespace Input
{
  class IDigitalInput
  {
  public:
    virtual void initialize() = 0;

    virtual void tick() = 0;

    virtual void registerOnChangeCallback(std::function<void(bool)> onChange) = 0;

    virtual bool currentValue() = 0;
  };

  class DigitalInput : public IDigitalInput
  {
  public:
    DigitalInput(hardwareAbstraction::Hal_IF &hal, uint8_t pin);

    void initialize() override;

    void tick() override;

    void registerOnChangeCallback(std::function<void(bool)> onChange) override;

    bool currentValue() override;

  private:
    hardwareAbstraction::Hal_IF &_hal;

    int _pin;

    std::function<void(bool)> _onChange;

    unsigned long _lastChange;
    bool _lastValue;
  };
}

#endif