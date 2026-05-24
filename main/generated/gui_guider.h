/*
 * Copyright 2026 NXP
 * NXP Proprietary. This software is owned or controlled by NXP and may only be
 * used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading, installing, activating and/or
 * otherwise using the software, you are agreeing that you have read, and that
 * you agree to comply with and are bound by, such license terms.  If you do not
 * agree to be bound by the applicable license terms, then you may not retain,
 * install, activate or otherwise use the software.
 */

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

typedef struct {

  lv_obj_t *screen;
  bool screen_del;

  // Tileview for page navigation
  lv_obj_t *screen_tileview_1;
  lv_obj_t *screen_tileview_1_tile_1;
  lv_obj_t *screen_tileview_1_tile_2;

  // Main page components (page 1)
  lv_obj_t *screen_ble;
  lv_obj_t *screen_city;
  lv_obj_t *screen_week;
  lv_obj_t *screen_wifi;
  lv_obj_t *screen_WiFi_IP;
  lv_obj_t *screen_BLE_MAC;
  lv_obj_t *screen_weather;
  lv_obj_t *screen_Temperature_img;
  lv_obj_t *screen_Humidity_img;
  lv_obj_t *screen_Humidity_txt;
  lv_obj_t *screen_Temperature_txt;
  lv_obj_t *screen_weatherdesc;
  lv_obj_t *screen_weathertxt;
  lv_obj_t *screen_digital_clock;
  lv_obj_t *screen_datetext;
  lv_obj_t *screen_pet;

  // Appliance control page components (page 2)
  lv_obj_t *screen_title;
  lv_obj_t *screen_cont_fan;
  lv_obj_t *screen_cont_curtain;
  lv_obj_t *screen_cont_air;
  lv_obj_t *screen_cont_light;
  lv_obj_t *screen_fan_65;
  lv_obj_t *screen_fan_speed;
  lv_obj_t *screen_fan_speed_label;
  lv_obj_t *screen_fan_mode;
  lv_obj_t *screen_fan_mode_label;
  lv_obj_t *screen_fan_switch;
  lv_obj_t *screen_fan_switch_label;
  lv_obj_t *screen_curtain;
  lv_obj_t *screen_curtain_curtail;
  lv_obj_t *screen_air;
  lv_obj_t *screen_Temperature_add;
  lv_obj_t *screen_Temperature_add_label;
  lv_obj_t *screen_Temperature_drop;
  lv_obj_t *screen_Temperature_drop_label;
  lv_obj_t *screen_air_switch;
  lv_obj_t *screen_air_switch_label;
  lv_obj_t *screen_air_detail;
  lv_obj_t *screen_air_detail_label;
  lv_obj_t *screen_temperature_display;
  lv_obj_t *screen_air_speed;
  lv_obj_t *screen_air_speed_label;
  lv_obj_t *screen_lignt;
  lv_obj_t *screen_kitchen;
  lv_obj_t *screen_kitchen_label;
  lv_obj_t *screen_livingroom;
  lv_obj_t *screen_livingroom_label;
  lv_obj_t *screen_study;
  lv_obj_t *screen_study_label;
  lv_obj_t *screen_bashroom;
  lv_obj_t *screen_bashroom_label;
  lv_obj_t *screen_light_mode;
  lv_obj_t *screen_light_mode_label;
  lv_obj_t *screen_light_detail;
  lv_obj_t *screen_light_detail_label;
} lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui *ui);

void ui_init_style(lv_style_t *style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t **new_scr, bool new_scr_del,
                           bool *old_scr_del, ui_setup_scr_t setup_scr,
                           lv_screen_load_anim_t anim_type, uint32_t time,
                           uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void *var, uint32_t duration, int32_t delay,
                  int32_t start_value, int32_t end_value,
                  lv_anim_path_cb_t path_cb, uint32_t repeat_cnt,
                  uint32_t repeat_delay, uint32_t playback_time,
                  uint32_t playback_delay, lv_anim_exec_xcb_t exec_cb,
                  lv_anim_start_cb_t start_cb, lv_anim_completed_cb_t ready_cb,
                  lv_anim_deleted_cb_t deleted_cb);

void init_scr_del_flag(lv_ui *ui);

void setup_bottom_layer(void);

void setup_ui(lv_ui *ui);

void video_play(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;

void setup_scr_screen(lv_ui *ui);

// Weather images
LV_IMAGE_DECLARE(_ble_icon_RGB565A8_50x50);
LV_IMAGE_DECLARE(_WIFI_RGB565A8_50x50);
LV_IMAGE_DECLARE(_weather_sunny_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_cloudy_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_overcast_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_light_rain_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_drizzle_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_showers_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_rain_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_heavy_rain_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_thundershower_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_storm_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_thunder_hail_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_freezing_rain_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_sleet_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_light_snow_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_medium_snow_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_heavy_snow_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_blizzard_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_snow_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_foggy_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_haze_RGB565A8_118x105);
LV_IMAGE_DECLARE(_weather_sandstorm_RGB565A8_118x105);

// Main page images
LV_IMAGE_DECLARE(_temperature_RGB565A8_47x37);
LV_IMAGE_DECLARE(_humidity_RGB565A8_32x34);
LV_IMAGE_DECLARE(_fan_RGB565A8_52x46);
LV_IMAGE_DECLARE(_happy_ox_RGB565A8_100x100);

// Appliance control page images
LV_IMAGE_DECLARE(_fan_RGB565A8_65x65);
LV_IMAGE_DECLARE(_curtain_RGB565A8_65x65);
LV_IMAGE_DECLARE(_air_conditioner_RGB565A8_65x65);
LV_IMAGE_DECLARE(_light_RGB565A8_63x65);
LV_IMAGE_DECLARE(_detail_RGB565A8_32x30);

// Fonts
LV_FONT_DECLARE(lv_font_GongFanLiZhongYuan_25);
LV_FONT_DECLARE(lv_font_GongFanLiZhongYuan_14);
LV_FONT_DECLARE(lv_font_Acme_Regular_16);
LV_FONT_DECLARE(lv_font_Alatsi_Regular_16);
LV_FONT_DECLARE(lv_font_montserratMedium_100);
LV_FONT_DECLARE(lv_font_Alatsi_Regular_25);
LV_FONT_DECLARE(lv_font_montserratMedium_12);
LV_FONT_DECLARE(lv_font_montserratMedium_14);
LV_FONT_DECLARE(lv_font_montserratMedium_16);
LV_FONT_DECLARE(lv_font_montserratMedium_17);
LV_FONT_DECLARE(lv_font_montserratMedium_25);
LV_FONT_DECLARE(lv_font_montserratMedium_30);

#ifdef __cplusplus
}
#endif
#endif
