#include <gtest/gtest.h>
#include "mocks/hal_mock.h"
#include "d_input.h"
#include <functional>

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SaveArgPointee;

class DigitalInput_Test : public ::testing::Test
{
protected:
  int mockPinNo = 1;

  std::function<void(void)> interruptCallback;

  testing::MockFunction<void(bool)> onChange_mock;

  virtual void SetUp()
  {
    // Start with mock Pin High
    ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(HIGH));

    // Start with device time at 1ms
    ON_CALL(hal_mock, millis).WillByDefault(Return(1));

    // Capture interruptCallback so that we can fake the interrupt firing
    ON_CALL(hal_mock, attachInterrupt(mockPinNo, _, CHANGE)).WillByDefault(SaveArg<1>(&interruptCallback));

    // Create Digital Input, register mock callback and initialize
    digitalInput = new Input::DigitalInput(hal_mock, mockPinNo);
    digitalInput->registerOnChangeCallback(onChange_mock.AsStdFunction());
    digitalInput->initialize();
  }

  NiceMock<Hal_mock> hal_mock{};
  Input::DigitalInput *digitalInput{nullptr};
};

TEST_F(DigitalInput_Test, when_input_changes)
{
  // Value changes to low and it has been 99 ms since last change
  EXPECT_CALL(hal_mock, millis).WillRepeatedly(Return(100));
  EXPECT_CALL(hal_mock, digitalRead(mockPinNo)).WillRepeatedly(Return(LOW));

  EXPECT_CALL(onChange_mock, Call(LOW)).Times(1);

  interruptCallback();
}

TEST_F(DigitalInput_Test, when_input_value_does_not_change)
{
  EXPECT_CALL(hal_mock, millis).WillRepeatedly(Return(100));
  EXPECT_CALL(hal_mock, digitalRead(mockPinNo)).WillRepeatedly(Return(HIGH)); // Value stays high

  EXPECT_CALL(onChange_mock, Call(LOW)).Times(0);

  interruptCallback();
}

TEST_F(DigitalInput_Test, when_input_changes_too_quickly)
{

  EXPECT_CALL(hal_mock, millis).WillRepeatedly(Return(4)); // Only 3 milliseconds since last change
  EXPECT_CALL(hal_mock, digitalRead(mockPinNo)).WillRepeatedly(Return(LOW));

  EXPECT_CALL(onChange_mock, Call(LOW)).Times(0);

  interruptCallback();
}
