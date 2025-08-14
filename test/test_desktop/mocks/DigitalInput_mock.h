#ifndef DIGITAL_INPUT_MOCK_H
#define DIGITAL_INPUT_MOCK_H

#include <gmock/gmock.h>

#include "d_input.h"

class DigitalInput_mock : public Input::IDigitalInput
{
public:
  MOCK_METHOD(void, initialize, (), (override));
  MOCK_METHOD(void, tick, (), (override));
  MOCK_METHOD(bool, currentValue, (), (override));
  MOCK_METHOD(void, registerOnChangeCallback, (std::function<void(bool)>), (override));

  // void registerOnChangeCallback(std::function<void(bool)> callback) override
  // {
  //   _callback = callback;
  // }

  // void triggerChange(bool newValue)
  // {
  //   _callback(newValue);
  // }

  // private:
  //   std::function<void(bool)> _callback;
};

#endif