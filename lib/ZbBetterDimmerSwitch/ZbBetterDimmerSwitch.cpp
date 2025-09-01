#include "ZbBetterDimmerSwitch.h"

ZbBetterDimmerSwitch::ZbBetterDimmerSwitch(uint8_t endpoint) : ZigbeeColorDimmerSwitch(endpoint) {};

void ZbBetterDimmerSwitch::moveBrightness(uint8_t step_mode, uint8_t step_size, uint16_t transition_time)
{
  if (_is_bound)
  {
    esp_zb_zcl_level_step_cmd_s cmd_req = {0};
    cmd_req.zcl_basic_cmd.src_endpoint = _endpoint;
    cmd_req.address_mode = ESP_ZB_APS_ADDR_MODE_DST_ADDR_ENDP_NOT_PRESENT;
    cmd_req.step_mode = step_mode; // 0 up, 1 down
    cmd_req.step_size = step_size;
    cmd_req.transition_time = transition_time;

    esp_zb_lock_acquire(portMAX_DELAY);
    esp_zb_zcl_level_step_cmd_req(&cmd_req);
    esp_zb_lock_release();
  }
  else
  {
    log_e("Light not bound");
  }
};

void ZbBetterDimmerSwitch::moveCTemp(uint8_t step_mode, uint8_t step_size, uint16_t transition_time)
{
  if (_is_bound)
  {
    esp_zb_zcl_color_step_color_temperature_cmd_t cmd_req = {0};
    cmd_req.zcl_basic_cmd.src_endpoint = _endpoint;
    cmd_req.address_mode = ESP_ZB_APS_ADDR_MODE_DST_ADDR_ENDP_NOT_PRESENT;
    cmd_req.move_mode = step_mode; // 1 up, 3 down
    cmd_req.step_size = step_size;
    cmd_req.transition_time = transition_time;

    esp_zb_lock_acquire(portMAX_DELAY);
    esp_zb_zcl_color_step_color_temperature_cmd_req(&cmd_req);
    esp_zb_lock_release();
  }
  else
  {
    log_e("Light not bound");
  }
};