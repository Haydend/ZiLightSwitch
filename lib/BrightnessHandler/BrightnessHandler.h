#ifndef BrightnessHandler_h
#define BrightnessHandler_h

#include "hal_if.h"
#include "ZbBetterDimmerSwitch.h"

class BrightnessHandler
{
public:
  BrightnessHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize);

  void Up();
  void Down();

private:
  hardwareAbstraction::Hal_IF &_hal;
  ZbBetterDimmerSwitch &_dimmerSwitch;
  int _stepSize;
  int _lastChange;
  int _currentChange;
};

#endif