#ifndef ZbBetterDimmerSwitch_h
#define ZbBetterDimmerSwitch_h

#include <Arduino.h>
#include "Zigbee.h"

static const uint8_t BRIGHTNESS_UP = 0;
static const uint8_t BRIGHTNESS_DOWN = 1;

static const uint8_t C_TEMP_UP = 1;
static const uint8_t C_TEMP_DOWN = 3;

class ZbBetterDimmerSwitch : public ZigbeeColorDimmerSwitch
{
public:
  ZbBetterDimmerSwitch(uint8_t endpoint);

  void moveBrightness(uint8_t step_mode, uint8_t step_size, uint16_t transition_time);

  void moveCTemp(uint8_t step_mode, uint8_t step_size, uint16_t transition_time);
};

#endif