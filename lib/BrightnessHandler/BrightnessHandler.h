#ifndef BrightnessHandler_h
#define BrightnessHandler_h

#include "hal_if.h"
#include "StepHandler.h"
#include "ZbBetterDimmerSwitch.h"

StepHandler BrightnessHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize);

#endif