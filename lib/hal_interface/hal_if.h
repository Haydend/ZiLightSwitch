#ifndef HAL_IF
#define HAL_IF

#if defined(ARDUINO)

#include <Arduino.h>

#else

#include "arduino_types.h"

#endif

namespace hardwareAbstraction
{

  // Hardware Abstraction Layer Interface class
  class Hal_IF
  {
  public:
    virtual ~Hal_IF() = default;

    virtual bool digitalReadMock(uint8_t pinId) const = 0;
    virtual void digitalWrite(uint8_t pinId, bool value) const = 0;
  };

} // hardwareAbstraction

#endif // HAL_IF