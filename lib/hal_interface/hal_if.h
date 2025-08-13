#ifndef HAL_IF
#define HAL_IF

#if defined(ARDUINO)

#include <Arduino.h>

#else

#include "arduino_types.h"
#include <functional>

#endif

namespace hardwareAbstraction
{

  // Hardware Abstraction Layer Interface class
  class Hal_IF
  {
  public:
    virtual ~Hal_IF() = default;

    virtual bool digitalRead(uint8_t pinId) const = 0;
    virtual void digitalWrite(uint8_t pinId, bool value) const = 0;
    virtual unsigned long millis() const = 0;
    virtual void attachInterrupt(uint8_t pinId, std::function<void(void)> intRoutine, int mode) const = 0;
  };

} // hardwareAbstraction

#endif // HAL_IF