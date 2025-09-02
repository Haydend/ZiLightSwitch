#include "BrightnessHandler.h"

StepHandler BrightnessHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize)
{
  SendCommand sendCommand = [&dimmerSwitch](StepDirection stepDirection, uint8_t stepSize, uint16_t transitionTime)
  {
    if (stepDirection == StepDirection::UP)
    {
      dimmerSwitch.moveBrightness(BRIGHTNESS_UP, stepSize, transitionTime);
    }
    else
    {
      dimmerSwitch.moveBrightness(BRIGHTNESS_DOWN, stepSize, transitionTime);
    }
  };

  StepHandler stepHandler = StepHandler(hal, stepSize, sendCommand);

  return stepHandler;
}
