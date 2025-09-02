#include <gtest/gtest.h>
#include "mocks/hal_mock.h"
#include "mocks/DigitalInput_mock.h"
#include "StepHandler.h"

using ::testing::_;
using ::testing::NiceMock;
using ::testing::Return;

class StepHandler_Test : public ::testing::Test
{
protected:
  testing::MockFunction<SendCommand> sendCommand_mock;
  NiceMock<Hal_mock> hal_mock{};

  StepHandler *stepHandler{nullptr};

  virtual void SetUp()
  {
    stepHandler = new StepHandler(hal_mock, 10, sendCommand_mock.AsStdFunction());

    // Start with device time at 1ms
    ON_CALL(hal_mock, millis).WillByDefault(Return(1));
  }
};

TEST_F(StepHandler_Test, UP_IS_CALLED_OVER_100ms_SINCE_START_UP)
{
  EXPECT_CALL(sendCommand_mock, Call(UP, 10, 1)).Times(1);

  ON_CALL(hal_mock, millis).WillByDefault(Return(105));
  stepHandler->Up();
}

TEST_F(StepHandler_Test, DOWN_IS_CALLED_OVER_100ms_SINCE_START_UP)
{
  EXPECT_CALL(sendCommand_mock, Call(DOWN, 10, 1)).Times(1);

  ON_CALL(hal_mock, millis).WillByDefault(Return(105));
  stepHandler->Down();
}

TEST_F(StepHandler_Test, UP_IS_MUTLIPLE_TIMES_INSIDE_100ms)
{
  // Calls should be 'grouped', so only 1 command is sent but for change 3 times the default value
  EXPECT_CALL(sendCommand_mock, Call(UP, 30, 3)).Times(1);

  ON_CALL(hal_mock, millis).WillByDefault(Return(40));
  stepHandler->Up();

  ON_CALL(hal_mock, millis).WillByDefault(Return(80));
  stepHandler->Up();

  ON_CALL(hal_mock, millis).WillByDefault(Return(120));
  stepHandler->Up();
}

TEST_F(StepHandler_Test, DOWN_IS_MUTLIPLE_TIMES_INSIDE_100ms)
{
  // Calls should be 'grouped', so only 1 command is sent but for change 3 times the default value
  EXPECT_CALL(sendCommand_mock, Call(DOWN, 30, 3)).Times(1);

  ON_CALL(hal_mock, millis).WillByDefault(Return(40));
  stepHandler->Down();

  ON_CALL(hal_mock, millis).WillByDefault(Return(80));
  stepHandler->Down();

  ON_CALL(hal_mock, millis).WillByDefault(Return(120));
  stepHandler->Down();
}

TEST_F(StepHandler_Test, UP_COMMANDS_ARE_RESET_AFTER_ONE_IS_SENT)
{
  EXPECT_CALL(sendCommand_mock, Call(UP, 20, 2)).Times(1); // Caused by up call at 120ms
  EXPECT_CALL(sendCommand_mock, Call(UP, 10, 1)).Times(1); // Caused by up call at 240ms

  // This should be stored
  ON_CALL(hal_mock, millis).WillByDefault(Return(60));
  stepHandler->Up();

  // This is over 100ms after startup, so should be sent
  ON_CALL(hal_mock, millis).WillByDefault(Return(120));
  stepHandler->Up();

  // This is over 100ms after the last command, so should be sent
  ON_CALL(hal_mock, millis).WillByDefault(Return(240));
  stepHandler->Up();
}

TEST_F(StepHandler_Test, DOWN_COMMANDS_ARE_RESET_AFTER_ONE_IS_SENT)
{
  EXPECT_CALL(sendCommand_mock, Call(DOWN, 20, 2)).Times(1); // Caused by up call at 120ms
  EXPECT_CALL(sendCommand_mock, Call(DOWN, 10, 1)).Times(1); // Caused by up call at 240ms

  // This should be stored
  ON_CALL(hal_mock, millis).WillByDefault(Return(60));
  stepHandler->Down();

  // This is over 100ms after startup, so should be sent
  ON_CALL(hal_mock, millis).WillByDefault(Return(120));
  stepHandler->Down();

  // This is over 100ms after the last command, so should be sent
  ON_CALL(hal_mock, millis).WillByDefault(Return(240));
  stepHandler->Down();
}