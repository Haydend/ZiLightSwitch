#include "BrightnessHandler.h"

StepHandler ColourTempHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize)
{

  SendCommand sendCommand = [&dimmerSwitch](StepDirection stepDirection, uint8_t stepSize, uint16_t transitionTime)
  {
    uint8_t stepMode = stepDirection == StepDirection::UP ? C_TEMP_UP : C_TEMP_DOWN;
    dimmerSwitch.moveCTemp(stepMode, stepSize, transitionTime);
  };

  StepHandler stepHandler = StepHandler(hal, stepSize, sendCommand);

  return stepHandler;
}