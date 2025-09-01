#include "BrightnessHandler.h"

BrightnessHandler::BrightnessHandler(hardwareAbstraction::Hal_IF &hal, ZbBetterDimmerSwitch &dimmerSwitch, int stepSize) : _hal(hal), _dimmerSwitch(dimmerSwitch)
{
  _stepSize = stepSize;
  _lastChange = _hal.millis();
  _currentChange = 0;
}

void BrightnessHandler::Up()
{
  _currentChange += _stepSize;

  // Only send a command every 100ms, to stop device being too 'chatty'
  if (_hal.millis() - _lastChange > 100)
  {
    _dimmerSwitch.moveBrightness(BRIGHTNESS_UP, _currentChange, _currentChange / _stepSize);
    _lastChange = _hal.millis();
    _currentChange = 0;
  }
}

void BrightnessHandler::Down()
{
  _currentChange += _stepSize;

  // Only send a command every 100ms, to stop device being too 'chatty'
  if (_hal.millis() - _lastChange > 100)
  {
    _dimmerSwitch.moveBrightness(BRIGHTNESS_DOWN, _currentChange, _currentChange / _stepSize);
    _lastChange = _hal.millis();
    _currentChange = 0;
  }
}