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

TEST_F(DigitalInput_Test, when_input_start_low_and_changes)
{
  EXPECT_CALL(onChange_mock, Call(HIGH)).Times(1);

  // Re-initialize the input, with the pin low
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->initialize();

  // Value changes to high and it has been 100 ms since last change
  ON_CALL(hal_mock, millis).WillByDefault(Return(100));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(HIGH));
  digitalInput->tick(); // interruptCallback();
}

TEST_F(DigitalInput_Test, when_input_changes)
{
  EXPECT_CALL(onChange_mock, Call(LOW)).Times(1);

  // Value changes to low and it has been 100 ms since last change
  ON_CALL(hal_mock, millis).WillByDefault(Return(100));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->tick(); // interruptCallback();
}

TEST_F(DigitalInput_Test, when_input_value_does_not_change)
{
  EXPECT_CALL(onChange_mock, Call(LOW)).Times(0);

  ON_CALL(hal_mock, millis).WillByDefault(Return(100));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(HIGH)); // Value stays high
  digitalInput->tick();                                                  // interruptCallback();
}

TEST_F(DigitalInput_Test, when_input_changes_too_quickly)
{
  EXPECT_CALL(onChange_mock, Call(LOW)).Times(0);

  ON_CALL(hal_mock, millis).WillByDefault(Return(4)); // Only 3 milliseconds since last change
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->tick(); // interruptCallback();
}

TEST_F(DigitalInput_Test, input_is_debounced)
{
  // Simluate a 'bebouncing' input and check onChange is only call once
  EXPECT_CALL(onChange_mock, Call(LOW)).Times(1);

  // Pin gos low, then bounces twice, before settling
  ON_CALL(hal_mock, millis).WillByDefault(Return(100));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->tick(); // interruptCallback();

  ON_CALL(hal_mock, millis).WillByDefault(Return(101));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(HIGH));
  digitalInput->tick(); // interruptCallback();

  ON_CALL(hal_mock, millis).WillByDefault(Return(102));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->tick(); // interruptCallback();

  ON_CALL(hal_mock, millis).WillByDefault(Return(103));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(HIGH));
  digitalInput->tick(); // interruptCallback();

  ON_CALL(hal_mock, millis).WillByDefault(Return(104));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->tick(); // interruptCallback();
}

TEST_F(DigitalInput_Test, changes_in_input_each_call_the_callback)
{
  EXPECT_CALL(onChange_mock, Call(LOW)).Times(1);
  EXPECT_CALL(onChange_mock, Call(HIGH)).Times(1);

  // Pin gos low, 100ms after starting
  ON_CALL(hal_mock, millis).WillByDefault(Return(100));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(LOW));
  digitalInput->tick(); // interruptCallback();

  // Pin gos high, 100ms after last change
  ON_CALL(hal_mock, millis).WillByDefault(Return(200));
  ON_CALL(hal_mock, digitalRead(mockPinNo)).WillByDefault(Return(HIGH));
  digitalInput->tick(); // interruptCallback();
}
