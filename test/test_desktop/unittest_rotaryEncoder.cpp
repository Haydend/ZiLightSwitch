#ifndef ARDUINO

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
  using CallbackFunctionMock = testing::MockFunction<void(void)>;
  CallbackFunctionMock onButtonPress_mock;
  CallbackFunctionMock onButtonRelease_mock;
  CallbackFunctionMock onRotateCW_mock;
  CallbackFunctionMock onRotateCCW_mock;

  virtual void SetUp()
  {
    // Start encoder with a and b pins both high
    EXPECT_CALL(hal_mock, digitalRead(2)).WillOnce(Return(HIGH));
    EXPECT_CALL(hal_mock, digitalRead(3)).WillOnce(Return(HIGH));

    rotaryEncoder = new RotaryEncoder(hal_mock, 1, 2, 3, onButtonPress_mock.AsStdFunction(), onButtonRelease_mock.AsStdFunction(), onRotateCW_mock.AsStdFunction(), onRotateCCW_mock.AsStdFunction());
  }

  virtual void TearDown()
  {
    delete rotaryEncoder;
  }

  // void onEvent() {}

  //
  NiceMock<Hal_mock> hal_mock{};
  RotaryEncoder *rotaryEncoder{nullptr};
};

TEST_F(rotaryEncoder_Test, reads_current_input_of_a_and_b)
{
  EXPECT_CALL(hal_mock, digitalRead(1)).WillRepeatedly(Return(HIGH)); // Keep Button unpressed

  // Mock Pin A changing before B
  EXPECT_CALL(hal_mock, digitalRead(2)).WillRepeatedly(Return(LOW));
  EXPECT_CALL(hal_mock, digitalRead(3)).WillRepeatedly(Return(HIGH));

  // Pin A changing first means we are rotating counter clock wise
  // Check CCW event callback is called
  EXPECT_CALL(onRotateCCW_mock, Call()).Times(1);

  // Check other event callbacks are never called
  EXPECT_CALL(onRotateCW_mock, Call()).Times(0);
  EXPECT_CALL(onButtonPress_mock, Call()).Times(0);
  EXPECT_CALL(onButtonRelease_mock, Call()).Times(0);

  // Because of debouncing, the pin needs to have changed for over 10 ticks before any action is taken
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();

  // Throw in another 11 ticks to check the event call back is not triggered more than once
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
  rotaryEncoder->tick();
}

#endif
