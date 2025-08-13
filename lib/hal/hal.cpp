#include "Arduino.h"
#include "FunctionalInterrupt.h"

#include "hal.h"

namespace hardwareAbstraction
{
  bool Hal::digitalRead(uint8_t pinId) const
  {
    return ::digitalRead(pinId);
  }

  void Hal::digitalWrite(uint8_t pinId, bool value) const
  {
    ::digitalWrite(pinId, value);
  }

  unsigned long Hal::millis() const
  {
    return ::millis();
  }

  void Hal::attachInterrupt(uint8_t pinId, std::function<void(void)> intRoutine, int mode) const
  {
    ::attachInterrupt(pinId, intRoutine, mode);
  }

} // hardwareAbstraction