#include "BrightnessHandler.h"

StepHandler ColourTempHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize)
{

  SendCommand sendCommand = [&dimmerSwitch](StepDirection stepDirection, uint8_t stepSize, uint16_t transitionTime)
  {
    if (stepDirection == StepDirection::UP)
    {
      dimmerSwitch.moveCTemp(C_TEMP_UP, stepSize, transitionTime);
    }
    else
    {
      dimmerSwitch.moveCTemp(C_TEMP_DOWN, stepSize, transitionTime);
    }
  };

  StepHandler stepHandler = StepHandler(hal, stepSize, sendCommand);

  return stepHandler;
}