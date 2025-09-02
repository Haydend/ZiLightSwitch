#ifndef StepHandler_h
#define StepHandler_h

#include "hal_if.h"
#include "ZbBetterDimmerSwitch.h"
#include <functional>

enum StepDirection
{
  UP,
  DOWN
};

typedef std::function<void(StepDirection stepDirection, uint8_t stepSize, uint16_t transitionTime)> SendCommand;

class StepHandler
{
public:
  StepHandler(hardwareAbstraction::Hal_IF &hal, int stepSize, SendCommand sendCommand);

  void Up();
  void Down();

private:
  hardwareAbstraction::Hal_IF &_hal;
  int _stepSize;
  SendCommand _sendCommand;

  int _lastChange;
  int _currentChange;
};

#endif