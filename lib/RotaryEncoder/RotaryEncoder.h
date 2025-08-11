#ifndef RotaryEncoder_h
#define RotaryEncoder_h

#include "hal_if.h"
#include <functional>

namespace RotaryEncoder
{

  enum Event
  {
    ROTATE_CW,
    ROTATE_CCW,
    BUTTON_PRESSED,
    BUTTON_RELEASED,
  };

  class RotaryEncoder
  {
  public:
    // ----- Constructor -----
    RotaryEncoder(hardwareAbstraction::Hal_IF &hal, int button, int pin1, int pin2, std::function<void(Event)> onEvent);

    ~RotaryEncoder() = default;

    void initialize();

    void tick();

  private:
    hardwareAbstraction::Hal_IF &_hal;

    int _button, _pin1, _pin2; // Arduino pins used for the encoder.

    bool _buttonValue, _pin1Value, _pin2Value;
    int _pin1ChangeCount, _pin2ChangeCount;

    std::function<void(Event)> _onEvent;
  };

}

#endif
