#ifndef RotaryEncoder_h
#define RotaryEncoder_h

#include "hal_if.h"
#include "d_input.h"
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
    RotaryEncoder(Input::IDigitalInput &encClick, Input::IDigitalInput &encA, Input::IDigitalInput &encB, std::function<void(Event)> onEvent);

    ~RotaryEncoder() = default;

    void initialize();

    void tick();

  private:
    Input::IDigitalInput &_encClick, &_encA, &_encB;

    std::function<void(Event)> _onEvent;

    void onClickChange(bool);
    void onEncAChange(bool);
    void onEncBChange(bool);
  };

}

#endif
