#include "RotaryEncoder.h"

namespace RotaryEncoder
{

  RotaryEncoder::RotaryEncoder(Input::IDigitalInput &encClick, Input::IDigitalInput &encA, Input::IDigitalInput &encB, std::function<void(Event)> onEvent) : _encClick(encClick), _encA(encA), _encB(encB)
  {
    _onEvent = onEvent;
  }

  void RotaryEncoder::initialize()
  {
    std::function<void(bool)> onClickWrapper = [this](bool value)
    {
      this->onClickChange(value);
    };
    _encClick.registerOnChangeCallback(onClickWrapper);
    _encClick.initialize();

    std::function<void(bool)> onEncAWrapper = [this](bool value)
    {
      this->onEncAChange(value);
    };
    _encA.registerOnChangeCallback(onEncAWrapper);
    _encA.initialize();

    std::function<void(bool)> onEncBWrapper = [this](bool value)
    {
      this->onEncBChange(value);
    };
    _encB.registerOnChangeCallback(onEncBWrapper);
    _encB.initialize();
  }

  void RotaryEncoder::tick()
  {
    _encClick.tick();
    _encA.tick();
    _encB.tick();
  }

  void RotaryEncoder::onClickChange(bool value)
  {
    if (!value)
    {
      _onEvent(BUTTON_PRESSED);
    }
    else
    {
      _onEvent(BUTTON_RELEASED);
    }
  }

  void RotaryEncoder::onEncAChange(bool aValue)
  {
    bool bValue = _encB.currentValue();
    if (aValue != bValue)
    {
      _onEvent(ROTATE_CCW);
    }
  }

  void RotaryEncoder::onEncBChange(bool bValue)
  {
    bool aValue = _encA.currentValue();
    if (bValue != aValue)
    {
      _onEvent(ROTATE_CW);
    }
  }

}