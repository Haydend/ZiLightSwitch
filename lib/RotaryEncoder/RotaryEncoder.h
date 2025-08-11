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
    RotaryEncoder(hardwareAbstraction::Hal_IF &hal, int encClick, int encA, int encB, std::function<void(Event)> onEvent);

    ~RotaryEncoder() = default;

    void initialize();

    void tick();

  private:
    hardwareAbstraction::Hal_IF &_hal;

    int _encClick, _encA, _encB; // Arduino pins used for the encoder.

    bool _encClickValue, _encAValue, _encBValue;
    int _encAChangeCount, _encBChangeCount;

    std::function<void(Event)> _onEvent;
  };

}

#endif
