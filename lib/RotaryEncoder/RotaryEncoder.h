#ifndef RotaryEncoder_h
#define RotaryEncoder_h

#include "hal_if.h"
#include <functional>

class RotaryEncoder
{
public:
  // ----- Constructor -----
  RotaryEncoder(hardwareAbstraction::Hal_IF &hal, int button, int pin1, int pin2, std::function<void(void)> onButtonPress, std::function<void(void)> onButtonRelease, std::function<void(void)> onRotateCW, std::function<void(void)> onRotateCCW);

  ~RotaryEncoder() = default;

  void tick();

private:
  hardwareAbstraction::Hal_IF &_hal;

  int _button, _pin1, _pin2; // Arduino pins used for the encoder.

  bool _buttonValue, _pin1Value, _pin2Value;
  int _pin1ChangeCount, _pin2ChangeCount;

  // Callbacks
  // using _onButtonPress = std::function<void *(void *)>;
  // using _onButtonRelease = std::function<void *(void *)>;
  // using _onRotateCW = std::function<void *(void *)>;
  // using _onRotateCCW = std::function<void *(void *)>;
  std::function<void(void)> _onButtonPress;
  std::function<void(void)> _onButtonRelease;
  std::function<void(void)> _onRotateCW;
  std::function<void(void)> _onRotateCCW;

  // // void (*_onButtonPress)();
  // void (*_onButtonRelease)();
  // void (*_onRotateCW)();
  // void (*_onRotateCCW)();
};

#endif
