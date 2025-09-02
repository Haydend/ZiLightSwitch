#include "BrightnessHandler.h"

StepHandler BrightnessHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize)
{
  SendCommand sendCommand = [&dimmerSwitch](StepDirection stepDirection, uint8_t stepSize, uint16_t transitionTime)
  {
    uint8_t stepMode = stepDirection == StepDirection::UP ? BRIGHTNESS_UP : BRIGHTNESS_DOWN;
    dimmerSwitch.moveBrightness(stepMode, stepSize, transitionTime);
  };

  StepHandler stepHandler = StepHandler(hal, stepSize, sendCommand);

  return stepHandler;
}
