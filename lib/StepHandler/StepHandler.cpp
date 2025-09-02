#include "StepHandler.h"
#include <functional>

StepHandler::StepHandler(hardwareAbstraction::Hal_IF &hal, int stepSize, SendCommand sendCommand) : _hal(hal)
{
  _stepSize = stepSize;
  _sendCommand = sendCommand;

  _lastChange = _hal.millis();
  _currentChange = 0;
}

void StepHandler::Up()
{
  _currentChange += _stepSize;

  // Only send a command every 100ms, to stop device being too 'chatty'
  if (_hal.millis() - _lastChange > 100)
  {
    _sendCommand(UP, _currentChange, _currentChange / _stepSize);
    _lastChange = _hal.millis();
    _currentChange = 0;
  }
}

void StepHandler::Down()
{
  _currentChange += _stepSize;

  // Only send a command every 100ms, to stop device being too 'chatty'
  if (_hal.millis() - _lastChange > 100)
  {
    _sendCommand(DOWN, _currentChange, _currentChange / _stepSize);
    _lastChange = _hal.millis();
    _currentChange = 0;
  }
}