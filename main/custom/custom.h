#ifndef __CUSTOM_H_
#define __CUSTOM_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "gui_guider.h"

void custom_init(lv_ui *ui);

// ========== ?????????????? ==========
void pet_key_init(void);
void pet_key_task(void *pvParameters);

// ========== UI ??????????? ==========
void ui_update_weather(int temp, int humidity, const char *weather_desc,
                       const char *city, int weather_code);
void ui_update_wifi_status(bool is_connected, const char *ip);
void ui_update_ble_status(bool is_connected, const char *mac);

// ???UI???????
void ui_update_ac_power(bool power);
void ui_update_ac_temperature(int temp);
void ui_update_ac_mode(int mode);
void ui_update_ac_speed(int speed);

// ???UI???????
void ui_update_light_kitchen(bool on);
void ui_update_light_livingroom(bool on);
void ui_update_light_study(bool on);
void ui_update_light_toilet(bool on);
void ui_update_light_mode(int mode);

// ????UI???????
void ui_update_fan_power(bool power);
void ui_update_fan_speed(int speed);
void ui_update_fan_mode(int mode);

// ????UI???????
void ui_update_curtain_position(int pos);

#ifdef __cplusplus
}
#endif
#endif /* __CUSTOM_H_ */
