#include <gtest/gtest.h>
#include "mocks/DigitalInput_mock.h"
#include "RotaryEncoder.h"
#include <tuple>

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

void onEvent() {}

class rotaryEncoder_Test : public ::testing::Test
{
protected:
  testing::MockFunction<void(RotaryEncoder::Event)> onEvent_mock;

  virtual void SetUp()
  {
    rotaryEncoder = new RotaryEncoder::RotaryEncoder(encClickInput_mock, encAInput_mock, encBInput_mock, onEvent_mock.AsStdFunction());
    rotaryEncoder->initialize();
  }

  NiceMock<DigitalInput_mock> encClickInput_mock{};
  NiceMock<DigitalInput_mock> encAInput_mock{};
  NiceMock<DigitalInput_mock> encBInput_mock{};

  RotaryEncoder::RotaryEncoder *rotaryEncoder{nullptr};
};

TEST_F(rotaryEncoder_Test, when_click_input_goes_low_a_button_pressed_event_is_triggered)
{
  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::BUTTON_PRESSED)).Times(1);

  encClickInput_mock.triggerChange(LOW);
}

TEST_F(rotaryEncoder_Test, when_click_input_goes_high_a_button_released_event_is_triggered)
{
  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::BUTTON_RELEASED)).Times(1);

  encClickInput_mock.triggerChange(HIGH);
}

TEST_F(rotaryEncoder_Test, when_input_a_goes_high_and_input_b_is_still_low_a_rotate_counter_clockwise_event_is_triggered)
{
  ON_CALL(encBInput_mock, currentValue()).WillByDefault(Return(LOW));

  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::ROTATE_CCW)).Times(1);

  encAInput_mock.triggerChange(HIGH);
}

TEST_F(rotaryEncoder_Test, when_input_a_goes_low_and_input_b_is_still_high_a_rotate_counter_clockwise_event_is_triggered)
{
  ON_CALL(encBInput_mock, currentValue()).WillByDefault(Return(HIGH));

  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::ROTATE_CCW)).Times(1);

  encAInput_mock.triggerChange(LOW);
}

TEST_F(rotaryEncoder_Test, when_input_a_goes_high_but_input_b_is_already_high_no_event_is_triggered)
{
  ON_CALL(encBInput_mock, currentValue()).WillByDefault(Return(HIGH));

  EXPECT_CALL(onEvent_mock, Call(_)).Times(0);

  encAInput_mock.triggerChange(HIGH);
}

TEST_F(rotaryEncoder_Test, when_input_a_goes_low_but_input_b_is_already_low_no_event_is_triggered)
{
  ON_CALL(encBInput_mock, currentValue()).WillByDefault(Return(LOW));

  EXPECT_CALL(onEvent_mock, Call(_)).Times(0);

  encAInput_mock.triggerChange(LOW);
}

TEST_F(rotaryEncoder_Test, when_input_b_goes_high_and_input_a_is_still_low_a_rotate_clockwise_event_is_triggered)
{
  ON_CALL(encAInput_mock, currentValue()).WillByDefault(Return(LOW));

  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::ROTATE_CW)).Times(1);

  encBInput_mock.triggerChange(HIGH);
}

TEST_F(rotaryEncoder_Test, when_input_b_goes_low_and_input_a_is_still_high_a_rotate_clockwise_event_is_triggered)
{
  ON_CALL(encAInput_mock, currentValue()).WillByDefault(Return(HIGH));

  EXPECT_CALL(onEvent_mock, Call(RotaryEncoder::ROTATE_CW)).Times(1);

  encBInput_mock.triggerChange(LOW);
}

TEST_F(rotaryEncoder_Test, when_input_b_goes_high_but_input_a_is_already_high_no_event_is_triggered)
{
  ON_CALL(encAInput_mock, currentValue()).WillByDefault(Return(HIGH));

  EXPECT_CALL(onEvent_mock, Call(_)).Times(0);

  encBInput_mock.triggerChange(HIGH);
}

TEST_F(rotaryEncoder_Test, when_input_b_goes_low_but_input_a_is_already_low_no_event_is_triggered)
{
  ON_CALL(encAInput_mock, currentValue()).WillByDefault(Return(LOW));

  EXPECT_CALL(onEvent_mock, Call(_)).Times(0);

  encBInput_mock.triggerChange(LOW);
}
