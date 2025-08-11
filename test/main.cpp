/* This main.cpp is the entry point for GoogleTest.
*  Run it with pio test -e native
*  Add parameter -vvv for test case details.
*/

#if defined(ARDUINO)
#include <Arduino.h>

void setup()
{
    // should be the same value as for the `test_speed` option in "platformio.ini"
    // default value is test_speed=115200
    Serial.begin(115200);

    // Initialize On-Chip test suites here
}

void loop()
{
  // Call On-Chip test entry point here


  // sleep for 1 sec
  delay(1000);
}

#else
// GoogleTest based tests entry point
#include <gtest/gtest.h>
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    // if you plan to use GMock, replace the line above with
    // ::testing::InitGoogleMock(&argc, argv);

    if (RUN_ALL_TESTS())
    ;

    // Always return zero-code and allow PlatformIO to parse results
    return 0;
}
#endif