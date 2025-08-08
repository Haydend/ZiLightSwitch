
#ifndef RotaryEncoder_h
#define RotaryEncoder_h

class RotaryEncoder
{
public:
  // ----- Constructor -----
  RotaryEncoder(int button, int pin1, int pin2, void onButtonPress(), void onButtonRelease(), void onRotateCW(), void onRotateCCW());

  void tick();

private:
  int _button, _pin1, _pin2; // Arduino pins used for the encoder.

  bool _buttonValue, _pin1Value, _pin2Value;
  int _pin1ChangeCount, _pin2ChangeCount;

  // Callbacks
  void (*_onButtonPress)();
  void (*_onButtonRelease)();
  void (*_onRotateCW)();
  void (*_onRotateCCW)();
};

#endif
