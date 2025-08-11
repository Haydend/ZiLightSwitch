#include <gtest/gtest.h>
#include "mocks/hal_mock.h"
#include "RotaryEncoder.h"

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

void onEvent() {}

class rotaryEncoder_Test : public ::testing::Test
{
protected:
  using CallbackFunction = testing::MockFunction<void(void)>;
  CallbackFunction onButtonPress_mock;
  CallbackFunction onButtonRelease_mock;
  CallbackFunction onRotateCW_mock;
  CallbackFunction onRotateCCW_mock;

  int encClick = 1;
  int encAPin = 2;
  int encBPin = 3;

  virtual void SetUp()
  {
    // Start encoder with a and b pins both high
    EXPECT_CALL(hal_mock, digitalRead(encAPin)).WillRepeatedly(Return(HIGH));
    EXPECT_CALL(hal_mock, digitalRead(encBPin)).WillRepeatedly(Return(HIGH));

    // Start button not pressed (pin is pulled high)
    EXPECT_CALL(hal_mock, digitalRead(encClick)).WillRepeatedly(Return(HIGH));

    rotaryEncoder = new RotaryEncoder(hal_mock, encClick, encAPin, encBPin, onButtonPress_mock.AsStdFunction(), onButtonRelease_mock.AsStdFunction(), onRotateCW_mock.AsStdFunction(), onRotateCCW_mock.AsStdFunction());
  }

  virtual void TearDown()
  {
    delete rotaryEncoder;
  }

  NiceMock<Hal_mock> hal_mock{};
  RotaryEncoder *rotaryEncoder{nullptr};
};

void tick11Times(RotaryEncoder *rotaryEncoder)
{
  for (int i = 0; i < 11; i++)
  {
    rotaryEncoder->tick();
  }
}

TEST_F(rotaryEncoder_Test, when_encA_changes_before_encB_CCW_event_callback_triggered)
{
  // Mock Pin A changing before B
  EXPECT_CALL(hal_mock, digitalRead(encAPin)).WillRepeatedly(Return(LOW));
  EXPECT_CALL(hal_mock, digitalRead(encBPin)).WillRepeatedly(Return(HIGH));

  // Pin A changing first means we are rotating counter clock wise
  // Check CCW event callback is called
  EXPECT_CALL(onRotateCCW_mock, Call()).Times(1);

  // Check other event callbacks are never called
  EXPECT_CALL(onRotateCW_mock, Call()).Times(0);
  EXPECT_CALL(onButtonPress_mock, Call()).Times(0);
  EXPECT_CALL(onButtonRelease_mock, Call()).Times(0);

  // Because of debouncing, the pin needs to have changed for over 10 ticks before any action is taken
  tick11Times(rotaryEncoder);

  // Throw in another 11 ticks to check the event call back is not triggered more than once
  tick11Times(rotaryEncoder);
}

TEST_F(rotaryEncoder_Test, when_encB_changes_before_encA_CW_event_callback_triggered)
{
  // Mock Pin A changing before B
  EXPECT_CALL(hal_mock, digitalRead(encAPin)).WillRepeatedly(Return(HIGH));
  EXPECT_CALL(hal_mock, digitalRead(encBPin)).WillRepeatedly(Return(LOW));

  // Pin B changing first means we are rotating clock wise
  // Check CW event callback is called
  EXPECT_CALL(onRotateCW_mock, Call()).Times(1);

  // Check other event callbacks are never called
  EXPECT_CALL(onRotateCCW_mock, Call()).Times(0);
  EXPECT_CALL(onButtonPress_mock, Call()).Times(0);
  EXPECT_CALL(onButtonRelease_mock, Call()).Times(0);

  // Because of debouncing, the pin needs to have changed for over 10 ticks before any action is taken
  tick11Times(rotaryEncoder);

  // Throw in another 11 ticks to check the event call back is not triggered more than once
  tick11Times(rotaryEncoder);
}
