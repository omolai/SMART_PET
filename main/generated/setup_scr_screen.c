/*

 * Copyright 2026 NXP

 * NXP Proprietary. This software is owned or controlled by NXP and may

 * only be used strictly in accordance with the applicable license

 * terms. By expressly accepting such terms or by downloading,

 * installing, activating and/or otherwise using the software, you are

 * agreeing that you have read, and that you agree to comply with and

 * are bound by, such license terms. If you do not agree to be bound by

 * the applicable license terms, then you may not retain, install,

 * activate or otherwise use the software.

 */

#include "custom.h"

#include "events_init.h"

#include "gui_guider.h"

#include "lvgl.h"

#include "widgets_init.h"

#include <stdio.h>

int screen_digital_clock_min_value = 25;

int screen_digital_clock_hour_value = 11;

int screen_digital_clock_sec_value = 50;

void setup_scr_screen(lv_ui *ui) {

  // Write codes screen

  ui->screen = lv_obj_create(NULL);

  lv_obj_set_size(ui->screen, 320, 480);

  lv_obj_set_scrollbar_mode(ui->screen, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.

  lv_obj_set_style_bg_opa(ui->screen, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen, lv_color_hex(0xd1e7db),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  // ============================================

  // Create Tileview for page navigation

  // ============================================

  ui->screen_tileview_1 = lv_tileview_create(ui->screen);

  lv_obj_set_pos(ui->screen_tileview_1, 0, 0);

  lv_obj_set_size(ui->screen_tileview_1, 320, 480);

  lv_obj_set_scrollbar_mode(ui->screen_tileview_1, LV_SCROLLBAR_MODE_OFF);

  // Create first tile (main page) - can swipe right to second page

  ui->screen_tileview_1_tile_1 =

      lv_tileview_add_tile(ui->screen_tileview_1, 0, 0, LV_DIR_RIGHT);

  // Create second tile (appliance control page) - can swipe left to first page

  ui->screen_tileview_1_tile_2 =

      lv_tileview_add_tile(ui->screen_tileview_1, 1, 0, LV_DIR_LEFT);

  // Style for tileview

  lv_obj_set_style_bg_opa(ui->screen_tileview_1, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_tileview_1, 0,

                          LV_PART_SCROLLBAR | LV_STATE_DEFAULT);

  // ============================================

  // PAGE 1: Main UI Components (on tile_1)

  // ============================================

  // Write codes screen_ble

  ui->screen_ble = lv_image_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_ble, 93, 13);

  lv_obj_set_size(ui->screen_ble, 50, 50);

  lv_obj_add_flag(ui->screen_ble, LV_OBJ_FLAG_CLICKABLE);

  lv_obj_add_flag(ui->screen_ble, LV_OBJ_FLAG_HIDDEN);

  lv_image_set_src(ui->screen_ble, &_ble_icon_RGB565A8_50x50);

  lv_image_set_pivot(ui->screen_ble, 50, 50);

  lv_image_set_rotation(ui->screen_ble, 0);

  // Write style for screen_ble, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.

  lv_obj_set_style_image_recolor_opa(ui->screen_ble, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_ble, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_city

  ui->screen_city = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_city, 167, 68);

  lv_obj_set_size(ui->screen_city, 55, 30);

  lv_label_set_text(ui->screen_city, "XX");

  lv_label_set_long_mode(ui->screen_city, LV_LABEL_LONG_WRAP);

  // Write style for screen_city, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.

  lv_obj_set_style_border_width(ui->screen_city, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_city, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_city, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_city, &lv_font_GongFanLiZhongYuan_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_city, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_city, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_city, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_city, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_city, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_city, 3, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_city, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_city, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_city, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_city, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_week

  ui->screen_week = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_week, 240, 68);

  lv_obj_set_size(ui->screen_week, 58, 27);

  lv_label_set_text(ui->screen_week, "XXX");

  lv_label_set_long_mode(ui->screen_week, LV_LABEL_LONG_WRAP);

  // Write style for screen_week, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.

  lv_obj_set_style_border_width(ui->screen_week, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_week, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_week, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_week, &lv_font_GongFanLiZhongYuan_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_week, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_week, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_week, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_week, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_week, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_week, 3, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_week, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_week, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_week, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_week, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_wifi - initial hidden

  ui->screen_wifi = lv_image_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_wifi, 25, 13);

  lv_obj_set_size(ui->screen_wifi, 50, 50);

  lv_obj_add_flag(ui->screen_wifi, LV_OBJ_FLAG_CLICKABLE);

  lv_obj_add_flag(ui->screen_wifi, LV_OBJ_FLAG_HIDDEN);

  lv_image_set_src(ui->screen_wifi, &_WIFI_RGB565A8_50x50);

  lv_image_set_pivot(ui->screen_wifi, 50, 50);

  lv_image_set_rotation(ui->screen_wifi, 0);

  // Write style for screen_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.

  lv_obj_set_style_image_recolor_opa(ui->screen_wifi, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_wifi, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_WiFi_IP - initial hidden

  ui->screen_WiFi_IP = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_WiFi_IP, 22, 68);

  lv_obj_set_size(ui->screen_WiFi_IP, 119, 16);

  lv_obj_add_flag(ui->screen_WiFi_IP, LV_OBJ_FLAG_HIDDEN);

  lv_label_set_text(ui->screen_WiFi_IP, "");

  lv_label_set_long_mode(ui->screen_WiFi_IP, LV_LABEL_LONG_WRAP);

  // Write style for screen_WiFi_IP

  lv_obj_set_style_border_width(ui->screen_WiFi_IP, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_WiFi_IP, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_WiFi_IP, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_WiFi_IP, &lv_font_Acme_Regular_16,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_WiFi_IP, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_WiFi_IP, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_WiFi_IP, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_WiFi_IP, LV_TEXT_ALIGN_LEFT,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_WiFi_IP, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_WiFi_IP, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_WiFi_IP, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_WiFi_IP, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_WiFi_IP, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_WiFi_IP, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_BLE_MAC - initial hidden

  ui->screen_BLE_MAC = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_BLE_MAC, 22, 89);

  lv_obj_set_size(ui->screen_BLE_MAC, 121, 15);

  lv_obj_add_flag(ui->screen_BLE_MAC, LV_OBJ_FLAG_HIDDEN);

  lv_label_set_text(ui->screen_BLE_MAC, "");

  lv_label_set_long_mode(ui->screen_BLE_MAC, LV_LABEL_LONG_WRAP);

  // Write style for screen_BLE_MAC

  lv_obj_set_style_border_width(ui->screen_BLE_MAC, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_BLE_MAC, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_BLE_MAC, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_BLE_MAC, &lv_font_Alatsi_Regular_16,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_BLE_MAC, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_BLE_MAC, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_BLE_MAC, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_BLE_MAC, LV_TEXT_ALIGN_LEFT,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_BLE_MAC, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_BLE_MAC, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_BLE_MAC, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_BLE_MAC, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_BLE_MAC, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_BLE_MAC, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_weather

  ui->screen_weather = lv_image_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_weather, 175, 230);

  lv_obj_set_size(ui->screen_weather, 118, 105);

  lv_obj_add_flag(ui->screen_weather, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_weather, &_weather_overcast_RGB565A8_118x105);

  lv_image_set_pivot(ui->screen_weather, 50, 50);

  lv_image_set_rotation(ui->screen_weather, 0);

  // Write style for screen_weather

  lv_obj_set_style_image_recolor_opa(ui->screen_weather, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_weather, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_Temperature_img

  ui->screen_Temperature_img = lv_image_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_Temperature_img, 15, 286);

  lv_obj_set_size(ui->screen_Temperature_img, 47, 37);

  lv_obj_add_flag(ui->screen_Temperature_img, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_Temperature_img, &_temperature_RGB565A8_47x37);

  lv_image_set_pivot(ui->screen_Temperature_img, 50, 50);

  lv_image_set_rotation(ui->screen_Temperature_img, 0);

  // Write style for screen_Temperature_img

  lv_obj_set_style_image_recolor_opa(ui->screen_Temperature_img, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_Temperature_img, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_Humidity_img

  ui->screen_Humidity_img = lv_image_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_Humidity_img, 22, 240);

  lv_obj_set_size(ui->screen_Humidity_img, 32, 34);

  lv_obj_add_flag(ui->screen_Humidity_img, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_Humidity_img, &_humidity_RGB565A8_32x34);

  lv_image_set_pivot(ui->screen_Humidity_img, 50, 50);

  lv_image_set_rotation(ui->screen_Humidity_img, 0);

  // Write style for screen_Humidity_img

  lv_obj_set_style_image_recolor_opa(ui->screen_Humidity_img, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_Humidity_img, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_Humidity_txt

  ui->screen_Humidity_txt = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_Humidity_txt, 69, 245);

  lv_obj_set_size(ui->screen_Humidity_txt, 80, 35);

  lv_label_set_text(ui->screen_Humidity_txt, "XX");

  lv_label_set_long_mode(ui->screen_Humidity_txt, LV_LABEL_LONG_WRAP);

  // Write style for screen_Humidity_txt

  lv_obj_set_style_border_width(ui->screen_Humidity_txt, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_Humidity_txt, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_Humidity_txt, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_Humidity_txt,

                             &lv_font_montserratMedium_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_Humidity_txt, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_Humidity_txt, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_Humidity_txt, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_Humidity_txt, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_Humidity_txt, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_Humidity_txt, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_Humidity_txt, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_Humidity_txt, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_Humidity_txt, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_Humidity_txt, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_Temperature_txt

  ui->screen_Temperature_txt = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_Temperature_txt, 69, 288);

  lv_obj_set_size(ui->screen_Temperature_txt, 80, 35);

  lv_label_set_text(ui->screen_Temperature_txt, "XX");

  lv_label_set_long_mode(ui->screen_Temperature_txt, LV_LABEL_LONG_WRAP);

  // Write style for screen_Temperature_txt

  lv_obj_set_style_border_width(ui->screen_Temperature_txt, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_Temperature_txt, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_Temperature_txt,

                              lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_Temperature_txt,

                             &lv_font_montserratMedium_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_Temperature_txt, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_Temperature_txt, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_Temperature_txt, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_Temperature_txt, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_Temperature_txt, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_Temperature_txt, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_Temperature_txt, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_Temperature_txt, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_Temperature_txt, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_Temperature_txt, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_weatherdesc (天气描述，中文)

  ui->screen_weatherdesc = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_weatherdesc, 165, 347);

  lv_obj_set_size(ui->screen_weatherdesc, 80, 25);

  lv_label_set_text(ui->screen_weatherdesc, "未获取");

  lv_label_set_long_mode(ui->screen_weatherdesc, LV_LABEL_LONG_WRAP);

  // Write style for screen_weatherdesc

  lv_obj_set_style_border_width(ui->screen_weatherdesc, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_weatherdesc, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_weatherdesc, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_weatherdesc,

                             &lv_font_GongFanLiZhongYuan_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_weatherdesc, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_weatherdesc, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_weatherdesc, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_weatherdesc, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_weatherdesc, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_weatherdesc, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_weatherdesc, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_weatherdesc, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_weatherdesc, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_weatherdesc, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_weathertxt (温度，数字+°C)

  ui->screen_weathertxt = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_weathertxt, 245, 347);

  lv_obj_set_size(ui->screen_weathertxt, 70, 25);

  lv_label_set_text(ui->screen_weathertxt, "--°C");

  lv_label_set_long_mode(ui->screen_weathertxt, LV_LABEL_LONG_WRAP);

  // Write style for screen_weathertxt

  lv_obj_set_style_border_width(ui->screen_weathertxt, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_weathertxt, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_weathertxt, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_weathertxt,

                             &lv_font_montserratMedium_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_weathertxt, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_weathertxt, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_weathertxt, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_weathertxt, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_weathertxt, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_weathertxt, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_weathertxt, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_weathertxt, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_weathertxt, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_weathertxt, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_digital_clock

  ui->screen_digital_clock = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_digital_clock, 10, 110);

  lv_obj_set_size(ui->screen_digital_clock, 300, 110);

  lv_label_set_text(ui->screen_digital_clock, "88:88");

  lv_label_set_long_mode(ui->screen_digital_clock, LV_LABEL_LONG_CLIP);

  // Write style for screen_digital_clock

  lv_obj_set_style_radius(ui->screen_digital_clock, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_digital_clock, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_digital_clock,

                             &lv_font_montserratMedium_100,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_digital_clock, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_digital_clock, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_digital_clock, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_digital_clock, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_digital_clock, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_digital_clock, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_digital_clock, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_digital_clock, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_digital_clock, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_datetext

  ui->screen_datetext = lv_label_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_datetext, 156, 26);

  lv_obj_set_size(ui->screen_datetext, 159, 29);

  lv_label_set_text(ui->screen_datetext, "9999/99/99");

  lv_obj_set_style_text_align(ui->screen_datetext, LV_TEXT_ALIGN_CENTER, 0);

  lv_obj_add_flag(ui->screen_datetext, LV_OBJ_FLAG_CLICKABLE);

  lv_obj_add_event_cb(ui->screen_datetext, screen_datetext_event_handler,

                      LV_EVENT_ALL, NULL);

  // Write style for screen_datetext

  lv_obj_set_style_text_color(ui->screen_datetext, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_datetext, &lv_font_Alatsi_Regular_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_datetext, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_datetext, 2,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_datetext, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_datetext, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_datetext, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_datetext, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_datetext, 5,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_datetext, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_datetext, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_datetext, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_pet

  ui->screen_pet = lv_image_create(ui->screen_tileview_1_tile_1);

  lv_obj_set_pos(ui->screen_pet, 34, 352);

  lv_obj_set_size(ui->screen_pet, 100, 100);

  lv_obj_add_flag(ui->screen_pet, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_pet, &_happy_ox_RGB565A8_100x100);

  lv_image_set_pivot(ui->screen_pet, 50, 50);

  lv_image_set_rotation(ui->screen_pet, 0);

  // Write style for screen_pet

  lv_obj_set_style_image_recolor_opa(ui->screen_pet, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_pet, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // ============================================

  // PAGE 2: Appliance Control UI Components (on tile_2)

  // ============================================

  // Write codes screen_title

  ui->screen_title = lv_label_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_title, 60, 25);

  lv_obj_set_size(ui->screen_title, 200, 30);

  lv_label_set_text(ui->screen_title, "家电控制面板");

  lv_label_set_long_mode(ui->screen_title, LV_LABEL_LONG_WRAP);

  // Write style for screen_title

  lv_obj_set_style_border_width(ui->screen_title, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_title, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_title, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_title, &lv_font_GongFanLiZhongYuan_25,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_title, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_title, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_title, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_title, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_title, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_title, 3,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_title, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_title, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_title, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_title, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_cont_fan

  ui->screen_cont_fan = lv_obj_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_cont_fan, 60, 91);

  lv_obj_set_size(ui->screen_cont_fan, 200, 75);

  lv_obj_set_scrollbar_mode(ui->screen_cont_fan, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen_cont_fan

  lv_obj_set_style_border_width(ui->screen_cont_fan, 2,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_opa(ui->screen_cont_fan, 255,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_color(ui->screen_cont_fan, lv_color_hex(0x2195f6),

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_side(ui->screen_cont_fan, LV_BORDER_SIDE_FULL,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_cont_fan, 8,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_cont_fan, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_cont_fan, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_cont_fan, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_cont_fan, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_cont_fan, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_cont_fan, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_cont_curtain

  ui->screen_cont_curtain = lv_obj_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_cont_curtain, 60, 172);

  lv_obj_set_size(ui->screen_cont_curtain, 200, 76);

  lv_obj_set_scrollbar_mode(ui->screen_cont_curtain, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen_cont_curtain

  lv_obj_set_style_border_width(ui->screen_cont_curtain, 2,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_opa(ui->screen_cont_curtain, 255,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_color(ui->screen_cont_curtain, lv_color_hex(0x2195f6),

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_side(ui->screen_cont_curtain, LV_BORDER_SIDE_FULL,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_cont_curtain, 8,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_cont_curtain, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_cont_curtain, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_cont_curtain, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_cont_curtain, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_cont_curtain, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_cont_curtain, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_cont_air

  ui->screen_cont_air = lv_obj_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_cont_air, 60, 253);

  lv_obj_set_size(ui->screen_cont_air, 200, 75);

  lv_obj_set_scrollbar_mode(ui->screen_cont_air, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen_cont_air

  lv_obj_set_style_border_width(ui->screen_cont_air, 2,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_opa(ui->screen_cont_air, 255,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_color(ui->screen_cont_air, lv_color_hex(0x2195f6),

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_side(ui->screen_cont_air, LV_BORDER_SIDE_FULL,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_cont_air, 8,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_cont_air, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_cont_air, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_cont_air, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_cont_air, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_cont_air, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_cont_air, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_cont_light

  ui->screen_cont_light = lv_obj_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_cont_light, 60, 334);

  lv_obj_set_size(ui->screen_cont_light, 200, 75);

  lv_obj_set_scrollbar_mode(ui->screen_cont_light, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen_cont_light

  lv_obj_set_style_border_width(ui->screen_cont_light, 2,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_opa(ui->screen_cont_light, 255,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_color(ui->screen_cont_light, lv_color_hex(0x2195f6),

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_side(ui->screen_cont_light, LV_BORDER_SIDE_FULL,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_cont_light, 8,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_cont_light, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_cont_light, 0,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_cont_light, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_cont_light, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_cont_light, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_cont_light, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_fan_65 (appliance icon - 65x65)

  ui->screen_fan_65 = lv_image_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_fan_65, 64, 95);

  lv_obj_set_size(ui->screen_fan_65, 65, 65);

  lv_obj_add_flag(ui->screen_fan_65, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_fan_65, &_fan_RGB565A8_65x65);

  lv_image_set_pivot(ui->screen_fan_65, 50, 50);

  lv_image_set_rotation(ui->screen_fan_65, 0);

  // Write style for screen_fan_65

  lv_obj_set_style_image_recolor_opa(ui->screen_fan_65, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_fan_65, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_fan_speed

  ui->screen_fan_speed = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_fan_speed, 132, 111);

  lv_obj_set_size(ui->screen_fan_speed, 36, 34);

  ui->screen_fan_speed_label = lv_label_create(ui->screen_fan_speed);

  lv_label_set_text(ui->screen_fan_speed_label, "风速");

  lv_label_set_long_mode(ui->screen_fan_speed_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_fan_speed_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_fan_speed, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_fan_speed_label, LV_PCT(100));

  // Write style for screen_fan_speed

  lv_obj_set_style_bg_opa(ui->screen_fan_speed, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_fan_speed, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_fan_speed, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_fan_speed, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_fan_speed, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_fan_speed, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_fan_speed, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_fan_speed,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_fan_speed, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_fan_speed, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_fan_mode

  ui->screen_fan_mode = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_fan_mode, 175, 111);

  lv_obj_set_size(ui->screen_fan_mode, 36, 34);

  ui->screen_fan_mode_label = lv_label_create(ui->screen_fan_mode);

  lv_label_set_text(ui->screen_fan_mode_label, "摇头");

  lv_label_set_long_mode(ui->screen_fan_mode_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_fan_mode_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_fan_mode, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_fan_mode_label, LV_PCT(100));

  // Write style for screen_fan_mode

  lv_obj_set_style_bg_opa(ui->screen_fan_mode, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_fan_mode, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_fan_mode, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_fan_mode, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_fan_mode, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_fan_mode, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_fan_mode, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_fan_mode,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_fan_mode, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_fan_mode, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_fan_switch

  ui->screen_fan_switch = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_fan_switch, 217, 111);

  lv_obj_set_size(ui->screen_fan_switch, 36, 34);

  ui->screen_fan_switch_label = lv_label_create(ui->screen_fan_switch);

  lv_label_set_text(ui->screen_fan_switch_label, "开关");

  lv_label_set_long_mode(ui->screen_fan_switch_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_fan_switch_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_fan_switch, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_fan_switch_label, LV_PCT(100));

  // Write style for screen_fan_switch

  lv_obj_set_style_bg_opa(ui->screen_fan_switch, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_fan_switch, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_fan_switch, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_fan_switch, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_fan_switch, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_fan_switch, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_fan_switch, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_fan_switch,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_fan_switch, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_fan_switch, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_curtain

  ui->screen_curtain = lv_image_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_curtain, 64, 176);

  lv_obj_set_size(ui->screen_curtain, 65, 65);

  lv_obj_add_flag(ui->screen_curtain, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_curtain, &_curtain_RGB565A8_65x65);

  lv_image_set_pivot(ui->screen_curtain, 50, 50);

  lv_image_set_rotation(ui->screen_curtain, 0);

  // Write style for screen_curtain

  lv_obj_set_style_image_recolor_opa(ui->screen_curtain, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_curtain, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_curtain_curtail

  ui->screen_curtain_curtail = lv_slider_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_curtain_curtail, 132, 203);

  lv_obj_set_size(ui->screen_curtain_curtail, 118, 10);

  lv_slider_set_range(ui->screen_curtain_curtail, 0, 100);

  lv_slider_set_mode(ui->screen_curtain_curtail, LV_SLIDER_MODE_NORMAL);

  lv_slider_set_value(ui->screen_curtain_curtail, 50, LV_ANIM_OFF);

  // Write style for screen_curtain_curtail

  lv_obj_set_style_bg_opa(ui->screen_curtain_curtail, 60,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_curtain_curtail, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_curtain_curtail, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_curtain_curtail, 8,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_outline_width(ui->screen_curtain_curtail, 0,

                                 LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_curtain_curtail, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write style for screen_curtain_curtail, Part: LV_PART_INDICATOR

  lv_obj_set_style_bg_opa(ui->screen_curtain_curtail, 255,

                          LV_PART_INDICATOR | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_curtain_curtail, lv_color_hex(0x2195f6),

                            LV_PART_INDICATOR | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_curtain_curtail, LV_GRAD_DIR_NONE,

                               LV_PART_INDICATOR | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_curtain_curtail, 8,

                          LV_PART_INDICATOR | LV_STATE_DEFAULT);

  // Write style for screen_curtain_curtail, Part: LV_PART_KNOB

  lv_obj_set_style_bg_opa(ui->screen_curtain_curtail, 255,

                          LV_PART_KNOB | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_curtain_curtail, lv_color_hex(0x2195f6),

                            LV_PART_KNOB | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_curtain_curtail, LV_GRAD_DIR_NONE,

                               LV_PART_KNOB | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_curtain_curtail, 8,

                          LV_PART_KNOB | LV_STATE_DEFAULT);

  // Write codes screen_air

  ui->screen_air = lv_image_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_air, 67, 257);

  lv_obj_set_size(ui->screen_air, 65, 65);

  lv_obj_add_flag(ui->screen_air, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_air, &_air_conditioner_RGB565A8_65x65);

  lv_image_set_pivot(ui->screen_air, 50, 50);

  lv_image_set_rotation(ui->screen_air, 0);

  // Write style for screen_air

  lv_obj_set_style_image_recolor_opa(ui->screen_air, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_air, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_Temperature_add

  ui->screen_Temperature_add = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_Temperature_add, 184, 257);

  lv_obj_set_size(ui->screen_Temperature_add, 30, 30);

  ui->screen_Temperature_add_label =

      lv_label_create(ui->screen_Temperature_add);

  lv_label_set_text(ui->screen_Temperature_add_label, "+");

  lv_label_set_long_mode(ui->screen_Temperature_add_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_Temperature_add_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_Temperature_add, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_Temperature_add_label, LV_PCT(100));

  // Write style for screen_Temperature_add

  lv_obj_set_style_bg_opa(ui->screen_Temperature_add, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_Temperature_add, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_Temperature_add, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_Temperature_add, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_Temperature_add, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_Temperature_add, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_Temperature_add,

                              lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_Temperature_add,

                             &lv_font_montserratMedium_30,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_Temperature_add, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_Temperature_add, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_Temperature_drop

  ui->screen_Temperature_drop = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_Temperature_drop, 184, 290);

  lv_obj_set_size(ui->screen_Temperature_drop, 30, 30);

  ui->screen_Temperature_drop_label =

      lv_label_create(ui->screen_Temperature_drop);

  lv_label_set_text(ui->screen_Temperature_drop_label, "-");

  lv_label_set_long_mode(ui->screen_Temperature_drop_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_Temperature_drop_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_Temperature_drop, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_Temperature_drop_label, LV_PCT(100));

  // Write style for screen_Temperature_drop

  lv_obj_set_style_bg_opa(ui->screen_Temperature_drop, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_Temperature_drop, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_Temperature_drop, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_Temperature_drop, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_Temperature_drop, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_Temperature_drop, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_Temperature_drop,

                              lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_Temperature_drop,

                             &lv_font_montserratMedium_30,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_Temperature_drop, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_Temperature_drop, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_air_switch

  ui->screen_air_switch = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_air_switch, 223, 290);

  lv_obj_set_size(ui->screen_air_switch, 30, 30);

  ui->screen_air_switch_label = lv_label_create(ui->screen_air_switch);

  lv_label_set_text(ui->screen_air_switch_label, "开关");

  lv_label_set_long_mode(ui->screen_air_switch_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_air_switch_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_air_switch, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_air_switch_label, LV_PCT(100));

  // Write style for screen_air_switch

  lv_obj_set_style_bg_opa(ui->screen_air_switch, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_air_switch, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_air_switch, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_air_switch, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_air_switch, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_air_switch, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_air_switch, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_air_switch,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_air_switch, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_air_switch, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_air_detail

  ui->screen_air_detail = lv_imagebutton_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_air_detail, 221, 257);

  lv_obj_set_size(ui->screen_air_detail, 32, 30);

  lv_imagebutton_set_src(ui->screen_air_detail, LV_IMAGEBUTTON_STATE_RELEASED,

                         &_detail_RGB565A8_32x30, NULL, NULL);

  ui->screen_air_detail_label = lv_label_create(ui->screen_air_detail);

  lv_label_set_text(ui->screen_air_detail_label, "");

  lv_label_set_long_mode(ui->screen_air_detail_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_air_detail_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_air_detail, 0, LV_STATE_DEFAULT);

  // Write style for screen_air_detail

  lv_obj_set_style_text_color(ui->screen_air_detail, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_air_detail,

                             &lv_font_montserratMedium_12,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_air_detail, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_air_detail, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_air_detail, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_recolor_opa(ui->screen_air_detail, 0,

                                     LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_image_opa(ui->screen_air_detail, 255,

                             LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_text_color(ui->screen_air_detail, lv_color_hex(0xFF33FF),

                              LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_text_font(ui->screen_air_detail,

                             &lv_font_montserratMedium_12,

                             LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_text_opa(ui->screen_air_detail, 255,

                            LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_shadow_width(ui->screen_air_detail, 0,

                                LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_image_recolor_opa(ui->screen_air_detail, 0,

                                     LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_image_opa(ui->screen_air_detail, 255,

                             LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_text_color(ui->screen_air_detail, lv_color_hex(0xFF33FF),

                              LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_text_font(ui->screen_air_detail,

                             &lv_font_montserratMedium_12,

                             LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_text_opa(ui->screen_air_detail, 255,

                            LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_shadow_width(ui->screen_air_detail, 0,

                                LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_image_recolor_opa(

      ui->screen_air_detail, 0, LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);

  lv_obj_set_style_image_opa(ui->screen_air_detail, 255,

                             LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);

  // Write codes screen_temperature_display

  ui->screen_temperature_display =

      lv_label_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_temperature_display, 142, 261);

  lv_obj_set_size(ui->screen_temperature_display, 33, 22);

  lv_label_set_text(ui->screen_temperature_display, "26C");

  lv_label_set_long_mode(ui->screen_temperature_display, LV_LABEL_LONG_WRAP);

  // Write style for screen_temperature_display

  lv_obj_set_style_border_width(ui->screen_temperature_display, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_temperature_display, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_temperature_display,

                              lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_temperature_display,

                             &lv_font_montserratMedium_17,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_temperature_display, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_letter_space(ui->screen_temperature_display, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_line_space(ui->screen_temperature_display, 0,

                                   LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_temperature_display,

                              LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_opa(ui->screen_temperature_display, 0,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_top(ui->screen_temperature_display, 3,

                           LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_right(ui->screen_temperature_display, 0,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_bottom(ui->screen_temperature_display, 0,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_pad_left(ui->screen_temperature_display, 0,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_temperature_display, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_air_speed

  ui->screen_air_speed = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_air_speed, 145, 290);

  lv_obj_set_size(ui->screen_air_speed, 30, 30);

  ui->screen_air_speed_label = lv_label_create(ui->screen_air_speed);

  lv_label_set_text(ui->screen_air_speed_label, "风速");

  lv_label_set_long_mode(ui->screen_air_speed_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_air_speed_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_air_speed, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_air_speed_label, LV_PCT(100));

  // Write style for screen_air_speed

  lv_obj_set_style_bg_opa(ui->screen_air_speed, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_air_speed, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_air_speed, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_air_speed, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_air_speed, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_air_speed, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_air_speed, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_air_speed,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_air_speed, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_air_speed, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_lignt

  ui->screen_lignt = lv_image_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_lignt, 71, 338);

  lv_obj_set_size(ui->screen_lignt, 63, 65);

  lv_obj_add_flag(ui->screen_lignt, LV_OBJ_FLAG_CLICKABLE);

  lv_image_set_src(ui->screen_lignt, &_light_RGB565A8_63x65);

  lv_image_set_pivot(ui->screen_lignt, 50, 50);

  lv_image_set_rotation(ui->screen_lignt, 0);

  // Write style for screen_lignt

  lv_obj_set_style_image_recolor_opa(ui->screen_lignt, 0,

                                     LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_opa(ui->screen_lignt, 255,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_kitchen

  ui->screen_kitchen = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_kitchen, 145, 373);

  lv_obj_set_size(ui->screen_kitchen, 30, 30);

  ui->screen_kitchen_label = lv_label_create(ui->screen_kitchen);

  lv_label_set_text(ui->screen_kitchen_label, "厨房");

  lv_label_set_long_mode(ui->screen_kitchen_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_kitchen_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_kitchen, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_kitchen_label, LV_PCT(100));

  // Write style for screen_kitchen

  lv_obj_set_style_bg_opa(ui->screen_kitchen, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_kitchen, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_kitchen, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_kitchen, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_kitchen, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_kitchen, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_kitchen, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_kitchen, &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_kitchen, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_kitchen, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_livingroom

  ui->screen_livingroom = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_livingroom, 145, 338);

  lv_obj_set_size(ui->screen_livingroom, 30, 30);

  ui->screen_livingroom_label = lv_label_create(ui->screen_livingroom);

  lv_label_set_text(ui->screen_livingroom_label, "客厅");

  lv_label_set_long_mode(ui->screen_livingroom_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_livingroom_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_livingroom, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_livingroom_label, LV_PCT(100));

  // Write style for screen_livingroom

  lv_obj_set_style_bg_opa(ui->screen_livingroom, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_livingroom, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_livingroom, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_livingroom, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_livingroom, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_livingroom, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_livingroom, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_livingroom,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_livingroom, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_livingroom, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_study

  ui->screen_study = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_study, 184, 373);

  lv_obj_set_size(ui->screen_study, 30, 30);

  ui->screen_study_label = lv_label_create(ui->screen_study);

  lv_label_set_text(ui->screen_study_label, "书房");

  lv_label_set_long_mode(ui->screen_study_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_study_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_study, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_study_label, LV_PCT(100));

  // Write style for screen_study

  lv_obj_set_style_bg_opa(ui->screen_study, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_study, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_study, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_study, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_study, 5, LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_study, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_study, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_study, &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_study, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_study, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_bashroom

  ui->screen_bashroom = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_bashroom, 184, 338);

  lv_obj_set_size(ui->screen_bashroom, 30, 30);

  ui->screen_bashroom_label = lv_label_create(ui->screen_bashroom);

  lv_label_set_text(ui->screen_bashroom_label, "厕所");

  lv_label_set_long_mode(ui->screen_bashroom_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_bashroom_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_bashroom, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_bashroom_label, LV_PCT(100));

  // Write style for screen_bashroom

  lv_obj_set_style_bg_opa(ui->screen_bashroom, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_bashroom, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_bashroom, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_bashroom, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_bashroom, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_bashroom, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_bashroom, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_bashroom,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_bashroom, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_bashroom, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_light_mode

  ui->screen_light_mode = lv_button_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_light_mode, 223, 373);

  lv_obj_set_size(ui->screen_light_mode, 30, 30);

  ui->screen_light_mode_label = lv_label_create(ui->screen_light_mode);

  lv_label_set_text(ui->screen_light_mode_label, "回家");

  lv_label_set_long_mode(ui->screen_light_mode_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_light_mode_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_light_mode, 0, LV_STATE_DEFAULT);

  lv_obj_set_width(ui->screen_light_mode_label, LV_PCT(100));

  // Write style for screen_light_mode

  lv_obj_set_style_bg_opa(ui->screen_light_mode, 255,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_color(ui->screen_light_mode, lv_color_hex(0x2195f6),

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_bg_grad_dir(ui->screen_light_mode, LV_GRAD_DIR_NONE,

                               LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_border_width(ui->screen_light_mode, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_radius(ui->screen_light_mode, 5,

                          LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_light_mode, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_color(ui->screen_light_mode, lv_color_hex(0xffffff),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_light_mode,

                             &lv_font_GongFanLiZhongYuan_14,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_light_mode, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_light_mode, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen_light_detail

  ui->screen_light_detail = lv_imagebutton_create(ui->screen_tileview_1_tile_2);

  lv_obj_set_pos(ui->screen_light_detail, 223, 338);

  lv_obj_set_size(ui->screen_light_detail, 32, 30);

  lv_imagebutton_set_src(ui->screen_light_detail, LV_IMAGEBUTTON_STATE_RELEASED,

                         &_detail_RGB565A8_32x30, NULL, NULL);

  ui->screen_light_detail_label = lv_label_create(ui->screen_light_detail);

  lv_label_set_text(ui->screen_light_detail_label, "");

  lv_label_set_long_mode(ui->screen_light_detail_label, LV_LABEL_LONG_WRAP);

  lv_obj_align(ui->screen_light_detail_label, LV_ALIGN_CENTER, 0, 0);

  lv_obj_set_style_pad_all(ui->screen_light_detail, 0, LV_STATE_DEFAULT);

  // Write style for screen_light_detail

  lv_obj_set_style_text_color(ui->screen_light_detail, lv_color_hex(0x000000),

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_font(ui->screen_light_detail,

                             &lv_font_montserratMedium_12,

                             LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_opa(ui->screen_light_detail, 255,

                            LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_text_align(ui->screen_light_detail, LV_TEXT_ALIGN_CENTER,

                              LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_shadow_width(ui->screen_light_detail, 0,

                                LV_PART_MAIN | LV_STATE_DEFAULT);

  lv_obj_set_style_image_recolor_opa(ui->screen_light_detail, 0,

                                     LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_image_opa(ui->screen_light_detail, 255,

                             LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_text_color(ui->screen_light_detail, lv_color_hex(0xFF33FF),

                              LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_text_font(ui->screen_light_detail,

                             &lv_font_montserratMedium_12,

                             LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_text_opa(ui->screen_light_detail, 255,

                            LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_shadow_width(ui->screen_light_detail, 0,

                                LV_PART_MAIN | LV_STATE_PRESSED);

  lv_obj_set_style_image_recolor_opa(ui->screen_light_detail, 0,

                                     LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_image_opa(ui->screen_light_detail, 255,

                             LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_text_color(ui->screen_light_detail, lv_color_hex(0xFF33FF),

                              LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_text_font(ui->screen_light_detail,

                             &lv_font_montserratMedium_12,

                             LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_text_opa(ui->screen_light_detail, 255,

                            LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_shadow_width(ui->screen_light_detail, 0,

                                LV_PART_MAIN | LV_STATE_CHECKED);

  lv_obj_set_style_image_recolor_opa(

      ui->screen_light_detail, 0, LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);

  lv_obj_set_style_image_opa(ui->screen_light_detail, 255,

                             LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);

  // The custom code of screen.

  // Update current screen layout.

  lv_obj_update_layout(ui->screen);
}
