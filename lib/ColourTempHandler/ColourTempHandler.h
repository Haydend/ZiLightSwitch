#ifndef ColourTempHandler_h
#define ColourTempHandler_h

#include "hal_if.h"
#include "StepHandler.h"
#include "ZbBetterDimmerSwitch.h"

StepHandler ColourTempHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize);

#endif