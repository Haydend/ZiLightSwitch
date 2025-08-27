#include <Arduino.h>
#include "Zigbee.h"

#include "hal.h"
#include "RotaryEncoder.h"
#include "d_input.h"

// #include "ZigbeeEP.h"
// #include "ha/esp_zigbee_ha_standard.h"

#define SWITCH_ENDPOINT_NUMBER 5

// uint8_t esp_zb_zcl_level_move_cmd_req(esp_zb_zcl_level_move_cmd_s *cmd_req);

class ZigbeBetterDimmerSwitch : public ZigbeeColorDimmerSwitch
{
public:
  ZigbeBetterDimmerSwitch(uint8_t endpoint) : ZigbeeColorDimmerSwitch(endpoint) {};

  void moveBrightness(uint8_t mode)
  {
    if (_is_bound)
    {
      esp_zb_zcl_level_step_cmd_s cmd_req = {0};
      cmd_req.zcl_basic_cmd.src_endpoint = _endpoint;
      cmd_req.address_mode = ESP_ZB_APS_ADDR_MODE_DST_ADDR_ENDP_NOT_PRESENT;
      cmd_req.step_mode = mode; // 0 up, 1 down
      cmd_req.step_size = 13;
      cmd_req.transition_time = 1;
      Serial.println("Sending cmd");
      esp_zb_lock_acquire(portMAX_DELAY);
      esp_zb_zcl_level_step_cmd_req(&cmd_req);
      esp_zb_lock_release();
      Serial.println("cmd sent");
    }
    else
    {
      log_e("Light not bound");
    }
  };

  void brightnessUp()
  {
    moveBrightness(0);
  };

  // Methods to control the light
  void brightnessDown()
  {
    moveBrightness(1);
  };
};

uint8_t encClickPin = D2;
uint8_t encAPin = D1;
uint8_t encBPin = D0;

void onRotaryEncoderEvent(RotaryEncoder::Event);

hardwareAbstraction::Hal hal = hardwareAbstraction::Hal();

Input::DigitalInput encClickInput = Input::DigitalInput(hal, encClickPin);
Input::DigitalInput encAInput = Input::DigitalInput(hal, encAPin);
Input::DigitalInput encBInput = Input::DigitalInput(hal, encBPin);

RotaryEncoder::RotaryEncoder rotaryEncoder = RotaryEncoder::RotaryEncoder(encClickInput, encAInput, encBInput, onRotaryEncoderEvent);

ZigbeBetterDimmerSwitch zbSwitch = ZigbeBetterDimmerSwitch(SWITCH_ENDPOINT_NUMBER);

void setup()
{
  Serial.begin(115200);

  pinMode(encClickPin, INPUT_PULLUP);
  pinMode(encAPin, INPUT_PULLUP);
  pinMode(encBPin, INPUT_PULLUP);

  rotaryEncoder.initialize();

  zbSwitch.setManufacturerAndModel("Espressif", "ZigbeeSwitch");
  zbSwitch.allowMultipleBinding(true);

  Zigbee.addEndpoint(&zbSwitch);

  if (!Zigbee.begin())
  {
    Serial.println("Zigbee failed to start!");
    Serial.println("Rebooting...");
    ESP.restart();
  }
  Serial.println("Connecting to network");
  while (!Zigbee.connected())
  {
    Serial.print(".");
    delay(100);
  }
  Serial.println();

  Serial.println("Setup Complete");
}

void loop() {}

bool buttonPressed = false;
bool rotateSincePressed = false;
void onButtonPress()
{
  buttonPressed = true;
  rotateSincePressed = false;
}

void onButtonRelease()
{
  if (!rotateSincePressed)
  {
    Serial.println("Toggle Light");
    zbSwitch.lightToggle();
  }

  buttonPressed = false;
}

void onRotateCW()
{
  rotateSincePressed = true;

  if (buttonPressed)
  {
    Serial.println("Colour Temperature Up");
  }
  else
  {
    zbSwitch.brightnessUp();

    Serial.println("Brightness Up");
  }
}

void onRotateCCW()
{
  rotateSincePressed = true;

  if (buttonPressed)
  {
    Serial.println("Colour Temperature Down");
  }
  else
  {
    zbSwitch.brightnessDown();
    Serial.println("Brightness Down");
  }
}

void onRotaryEncoderEvent(RotaryEncoder::Event event)
{
  if (event == RotaryEncoder::ROTATE_CW)
  {
    onRotateCW();
  }
  else if (event == RotaryEncoder::ROTATE_CCW)
  {
    onRotateCCW();
  }
  else if (event == RotaryEncoder::BUTTON_PRESSED)
  {
    onButtonPress();
  }
  else if (event == RotaryEncoder::BUTTON_RELEASED)
  {
    onButtonRelease();
  }
  else
  {
    Serial.println("ERROR - Unknown event " + event);
  }
}