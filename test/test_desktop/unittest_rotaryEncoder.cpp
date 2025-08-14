#include <gtest/gtest.h>
#include "mocks/DigitalInput_mock.h"
#include "RotaryEncoder.h"

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

void onEvent() {}

class rotaryEncoder_Test : public ::testing::Test
{
protected:
  testing::MockFunction<void(RotaryEncoder::Event)> onEvent_mock;

  int encClick = 1;
  int encAPin = 2;
  int encBPin = 3;

  virtual void SetUp()
  {
    // encClickInput_mock = new DigitalInput_mock::DigitalInput_mock();

    rotaryEncoder = new RotaryEncoder::RotaryEncoder(encClickInput_mock, encAInput_mock, encBInput_mock, onEvent_mock.AsStdFunction());
    //rotaryEncoder->initialize();
  }

  NiceMock<DigitalInput_mock> encClickInput_mock{};
  NiceMock<DigitalInput_mock> encAInput_mock{};
  NiceMock<DigitalInput_mock> encBInput_mock{};

  RotaryEncoder::RotaryEncoder *rotaryEncoder{nullptr};
};

TEST_F(rotaryEncoder_Test, when_encA_changes_before_encB_CCW_event_callback_triggered)
{
  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::BUTTON_PRESSED)).Times(1);

  // encClickInput_mock.triggerChange(false);
}