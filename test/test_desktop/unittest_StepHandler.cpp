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