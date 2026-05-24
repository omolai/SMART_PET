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

#include "custom.h"
#include "events_init.h"
#include "gui_guider.h"
#include "lvgl.h"
#include "widgets_init.h"
#include <stdio.h>

/* =======================================================
 * ???2????????? - ?л??????1 (???????)
 * ======================================================= */
static void screen2_swipe_right_event_cb(lv_event_t *e);

void setup_scr_screen2(lv_ui *ui) {
  // Write codes screen2
  ui->screen2 = lv_obj_create(NULL);
  lv_obj_set_size(ui->screen2, 320, 480);
  lv_obj_set_scrollbar_mode(ui->screen2, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2, lv_color_hex(0xd1e7db),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_tileview_1
  ui->screen2_tileview_1 = lv_tileview_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_tileview_1, 40, 79);
  lv_obj_set_size(ui->screen2_tileview_1, 240, 360);
  lv_obj_set_scrollbar_mode(ui->screen2_tileview_1, LV_SCROLLBAR_MODE_OFF);
  ui->screen2_tileview_1_tile =
      lv_tileview_add_tile(ui->screen2_tileview_1, 0, 0, LV_DIR_RIGHT);

  // Write style for screen2_tileview_1, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_tileview_1, 97,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_tileview_1, lv_color_hex(0xf6f6f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_tileview_1, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_tileview_1, 8,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_tileview_1, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write style for screen2_tileview_1, Part: LV_PART_SCROLLBAR, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_tileview_1, 255,
                          LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_tileview_1, lv_color_hex(0xeaeff3),
                            LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_tileview_1, LV_GRAD_DIR_NONE,
                               LV_PART_SCROLLBAR | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_tileview_1, 0,
                          LV_PART_SCROLLBAR | LV_STATE_DEFAULT);

  // Write codes screen2_title
  ui->screen2_title = lv_label_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_title, 60, 25);
  lv_obj_set_size(ui->screen2_title, 200, 30);
  lv_label_set_text(ui->screen2_title, "?????????");
  lv_label_set_long_mode(ui->screen2_title, LV_LABEL_LONG_WRAP);

  // Write style for screen2_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
  lv_obj_set_style_border_width(ui->screen2_title, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_title, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_title, lv_color_hex(0x000000),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_title, &lv_font_GongFanLiZhongYuan_25,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_title, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_letter_space(ui->screen2_title, 0,
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_line_space(ui->screen2_title, 0,
                                   LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_title, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui->screen2_title, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_top(ui->screen2_title, 3,
                           LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_right(ui->screen2_title, 0,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_bottom(ui->screen2_title, 0,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_left(ui->screen2_title, 0,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_title, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_cont_fan
  ui->screen2_cont_fan = lv_obj_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_cont_fan, 60, 91);
  lv_obj_set_size(ui->screen2_cont_fan, 200, 75);
  lv_obj_set_scrollbar_mode(ui->screen2_cont_fan, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen2_cont_fan, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_border_width(ui->screen2_cont_fan, 2,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_opa(ui->screen2_cont_fan, 255,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_color(ui->screen2_cont_fan, lv_color_hex(0x2195f6),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_side(ui->screen2_cont_fan, LV_BORDER_SIDE_FULL,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_cont_fan, 8,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui->screen2_cont_fan, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_top(ui->screen2_cont_fan, 0,
                           LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_bottom(ui->screen2_cont_fan, 0,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_left(ui->screen2_cont_fan, 0,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_right(ui->screen2_cont_fan, 0,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_cont_fan, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_cont_curtain
  ui->screen2_cont_curtain = lv_obj_create(ui->screen2_cont_fan);
  lv_obj_set_pos(ui->screen2_cont_curtain, 0, 91);
  lv_obj_set_size(ui->screen2_cont_curtain, 200, 76);
  lv_obj_set_scrollbar_mode(ui->screen2_cont_curtain, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen2_cont_curtain, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_border_width(ui->screen2_cont_curtain, 2,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_opa(ui->screen2_cont_curtain, 255,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_color(ui->screen2_cont_curtain,
                                lv_color_hex(0x2195f6),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_side(ui->screen2_cont_curtain, LV_BORDER_SIDE_FULL,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_cont_curtain, 8,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui->screen2_cont_curtain, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_top(ui->screen2_cont_curtain, 0,
                           LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_bottom(ui->screen2_cont_curtain, 0,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_left(ui->screen2_cont_curtain, 0,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_right(ui->screen2_cont_curtain, 0,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_cont_curtain, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_cont_air
  ui->screen2_cont_air = lv_obj_create(ui->screen2_cont_curtain);
  lv_obj_set_pos(ui->screen2_cont_air, 0, 90);
  lv_obj_set_size(ui->screen2_cont_air, 200, 75);
  lv_obj_set_scrollbar_mode(ui->screen2_cont_air, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen2_cont_air, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_border_width(ui->screen2_cont_air, 2,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_opa(ui->screen2_cont_air, 255,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_color(ui->screen2_cont_air, lv_color_hex(0x2195f6),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_side(ui->screen2_cont_air, LV_BORDER_SIDE_FULL,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_cont_air, 8,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui->screen2_cont_air, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_top(ui->screen2_cont_air, 0,
                           LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_bottom(ui->screen2_cont_air, 0,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_left(ui->screen2_cont_air, 0,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_right(ui->screen2_cont_air, 0,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_cont_air, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_cont_light
  ui->screen2_cont_light = lv_obj_create(ui->screen2_cont_air);
  lv_obj_set_pos(ui->screen2_cont_light, 0, 90);
  lv_obj_set_size(ui->screen2_cont_light, 200, 75);
  lv_obj_set_scrollbar_mode(ui->screen2_cont_light, LV_SCROLLBAR_MODE_OFF);

  // Write style for screen2_cont_light, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_border_width(ui->screen2_cont_light, 2,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_opa(ui->screen2_cont_light, 255,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_color(ui->screen2_cont_light, lv_color_hex(0x2195f6),
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_side(ui->screen2_cont_light, LV_BORDER_SIDE_FULL,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_cont_light, 8,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui->screen2_cont_light, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_top(ui->screen2_cont_light, 0,
                           LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_bottom(ui->screen2_cont_light, 0,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_left(ui->screen2_cont_light, 0,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_right(ui->screen2_cont_light, 0,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_cont_light, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_fan
  ui->screen2_fan = lv_image_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_fan, 64, 95);
  lv_obj_set_size(ui->screen2_fan, 65, 65);
  lv_obj_add_flag(ui->screen2_fan, LV_OBJ_FLAG_CLICKABLE);
  lv_image_set_src(ui->screen2_fan, &_fan_RGB565A8_65x65);
  lv_image_set_pivot(ui->screen2_fan, 50, 50);
  lv_image_set_rotation(ui->screen2_fan, 0);

  // Write style for screen2_fan, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
  lv_obj_set_style_image_recolor_opa(ui->screen2_fan, 0,
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_image_opa(ui->screen2_fan, 255,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_fan_speed
  ui->screen2_fan_speed = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_fan_speed, 132, 111);
  lv_obj_set_size(ui->screen2_fan_speed, 36, 34);
  ui->screen2_fan_speed_label = lv_label_create(ui->screen2_fan_speed);
  lv_label_set_text(ui->screen2_fan_speed_label, "????");
  lv_label_set_long_mode(ui->screen2_fan_speed_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_fan_speed_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_fan_speed, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_fan_speed_label, LV_PCT(100));

  // Write style for screen2_fan_speed, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_fan_speed, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_fan_speed, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_fan_speed, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_fan_speed, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_fan_speed, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_fan_speed, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_fan_speed, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_fan_speed,
                             &lv_font_montserratMedium_16,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_fan_speed, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_fan_speed, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_fan_mode
  ui->screen2_fan_mode = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_fan_mode, 175, 111);
  lv_obj_set_size(ui->screen2_fan_mode, 36, 34);
  ui->screen2_fan_mode_label = lv_label_create(ui->screen2_fan_mode);
  lv_label_set_text(ui->screen2_fan_mode_label, "??");
  lv_label_set_long_mode(ui->screen2_fan_mode_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_fan_mode_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_fan_mode, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_fan_mode_label, LV_PCT(100));

  // Write style for screen2_fan_mode, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_fan_mode, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_fan_mode, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_fan_mode, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_fan_mode, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_fan_mode, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_fan_mode, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_fan_mode, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_fan_mode, &lv_font_montserratMedium_16,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_fan_mode, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_fan_mode, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_fan_switch
  ui->screen2_fan_switch = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_fan_switch, 217, 111);
  lv_obj_set_size(ui->screen2_fan_switch, 36, 34);
  ui->screen2_fan_switch_label = lv_label_create(ui->screen2_fan_switch);
  lv_label_set_text(ui->screen2_fan_switch_label, "????");
  lv_label_set_long_mode(ui->screen2_fan_switch_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_fan_switch_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_fan_switch, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_fan_switch_label, LV_PCT(100));

  // Write style for screen2_fan_switch, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_fan_switch, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_fan_switch, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_fan_switch, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_fan_switch, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_fan_switch, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_fan_switch, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_fan_switch, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_fan_switch,
                             &lv_font_montserratMedium_16,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_fan_switch, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_fan_switch, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_curtain
  ui->screen2_curtain = lv_image_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_curtain, 64, 189);
  lv_obj_set_size(ui->screen2_curtain, 65, 65);
  lv_obj_add_flag(ui->screen2_curtain, LV_OBJ_FLAG_CLICKABLE);
  lv_image_set_src(ui->screen2_curtain, &_curtain_RGB565A8_65x65);
  lv_image_set_pivot(ui->screen2_curtain, 50, 50);
  lv_image_set_rotation(ui->screen2_curtain, 0);

  // Write style for screen2_curtain, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_image_recolor_opa(ui->screen2_curtain, 0,
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_image_opa(ui->screen2_curtain, 255,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_curtain_curtail
  ui->screen2_curtain_curtail = lv_slider_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_curtain_curtail, 132, 216);
  lv_obj_set_size(ui->screen2_curtain_curtail, 118, 10);
  lv_slider_set_range(ui->screen2_curtain_curtail, 0, 100);
  lv_slider_set_mode(ui->screen2_curtain_curtail, LV_SLIDER_MODE_NORMAL);
  lv_slider_set_value(ui->screen2_curtain_curtail, 50, LV_ANIM_OFF);

  // Write style for screen2_curtain_curtail, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_curtain_curtail, 60,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_curtain_curtail, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_curtain_curtail, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_curtain_curtail, 8,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_outline_width(ui->screen2_curtain_curtail, 0,
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_curtain_curtail, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write style for screen2_curtain_curtail, Part: LV_PART_INDICATOR, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_curtain_curtail, 255,
                          LV_PART_INDICATOR | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_curtain_curtail, lv_color_hex(0x2195f6),
                            LV_PART_INDICATOR | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_curtain_curtail, LV_GRAD_DIR_NONE,
                               LV_PART_INDICATOR | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_curtain_curtail, 8,
                          LV_PART_INDICATOR | LV_STATE_DEFAULT);

  // Write style for screen2_curtain_curtail, Part: LV_PART_KNOB, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_curtain_curtail, 255,
                          LV_PART_KNOB | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_curtain_curtail, lv_color_hex(0x2195f6),
                            LV_PART_KNOB | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_curtain_curtail, LV_GRAD_DIR_NONE,
                               LV_PART_KNOB | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_curtain_curtail, 8,
                          LV_PART_KNOB | LV_STATE_DEFAULT);

  // Write codes screen2_air
  ui->screen2_air = lv_image_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_air, 67, 282);
  lv_obj_set_size(ui->screen2_air, 65, 65);
  lv_obj_add_flag(ui->screen2_air, LV_OBJ_FLAG_CLICKABLE);
  lv_image_set_src(ui->screen2_air, &_air_conditioner_RGB565A8_65x65);
  lv_image_set_pivot(ui->screen2_air, 50, 50);
  lv_image_set_rotation(ui->screen2_air, 0);

  // Write style for screen2_air, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
  lv_obj_set_style_image_recolor_opa(ui->screen2_air, 0,
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_image_opa(ui->screen2_air, 255,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_Temperature_add
  ui->screen2_Temperature_add = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_Temperature_add, 184, 282);
  lv_obj_set_size(ui->screen2_Temperature_add, 30, 30);
  ui->screen2_Temperature_add_label =
      lv_label_create(ui->screen2_Temperature_add);
  lv_label_set_text(ui->screen2_Temperature_add_label, "+");
  lv_label_set_long_mode(ui->screen2_Temperature_add_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_Temperature_add_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_Temperature_add, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_Temperature_add_label, LV_PCT(100));

  // Write style for screen2_Temperature_add, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_Temperature_add, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_Temperature_add, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_Temperature_add, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_Temperature_add, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_Temperature_add, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_Temperature_add, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_Temperature_add,
                              lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_Temperature_add,
                             &lv_font_montserratMedium_30,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_Temperature_add, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_Temperature_add, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_Temperature_drop
  ui->screen2_Temperature_drop = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_Temperature_drop, 184, 315);
  lv_obj_set_size(ui->screen2_Temperature_drop, 30, 30);
  ui->screen2_Temperature_drop_label =
      lv_label_create(ui->screen2_Temperature_drop);
  lv_label_set_text(ui->screen2_Temperature_drop_label, "-");
  lv_label_set_long_mode(ui->screen2_Temperature_drop_label,
                         LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_Temperature_drop_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_Temperature_drop, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_Temperature_drop_label, LV_PCT(100));

  // Write style for screen2_Temperature_drop, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_Temperature_drop, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_Temperature_drop,
                            lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_Temperature_drop, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_Temperature_drop, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_Temperature_drop, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_Temperature_drop, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_Temperature_drop,
                              lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_Temperature_drop,
                             &lv_font_montserratMedium_30,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_Temperature_drop, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_Temperature_drop,
                              LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_air_switch
  ui->screen2_air_switch = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_air_switch, 223, 315);
  lv_obj_set_size(ui->screen2_air_switch, 30, 30);
  ui->screen2_air_switch_label = lv_label_create(ui->screen2_air_switch);
  lv_label_set_text(ui->screen2_air_switch_label, "????");
  lv_label_set_long_mode(ui->screen2_air_switch_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_air_switch_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_air_switch, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_air_switch_label, LV_PCT(100));

  // Write style for screen2_air_switch, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_air_switch, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_air_switch, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_air_switch, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_air_switch, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_air_switch, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_air_switch, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_air_switch, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_air_switch,
                             &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_air_switch, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_air_switch, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_air_detail
  ui->screen2_air_detail = lv_imagebutton_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_air_detail, 221, 282);
  lv_obj_set_size(ui->screen2_air_detail, 32, 30);
  lv_imagebutton_set_src(ui->screen2_air_detail, LV_IMAGEBUTTON_STATE_RELEASED,
                         &_detail_RGB565A8_32x30, NULL, NULL);
  ui->screen2_air_detail_label = lv_label_create(ui->screen2_air_detail);
  lv_label_set_text(ui->screen2_air_detail_label, "");
  lv_label_set_long_mode(ui->screen2_air_detail_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_air_detail_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_air_detail, 0, LV_STATE_DEFAULT);

  // Write style for screen2_air_detail, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_text_color(ui->screen2_air_detail, lv_color_hex(0x000000),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_air_detail,
                             &lv_font_montserratMedium_12,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_air_detail, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_air_detail, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_air_detail, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write style for screen2_air_detail, Part: LV_PART_MAIN, State:
  // LV_STATE_PRESSED.
  lv_obj_set_style_image_recolor_opa(ui->screen2_air_detail, 0,
                                     LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_image_opa(ui->screen2_air_detail, 255,
                             LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_text_color(ui->screen2_air_detail, lv_color_hex(0xFF33FF),
                              LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_text_font(ui->screen2_air_detail,
                             &lv_font_montserratMedium_12,
                             LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_text_opa(ui->screen2_air_detail, 255,
                            LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_shadow_width(ui->screen2_air_detail, 0,
                                LV_PART_MAIN | LV_STATE_PRESSED);

  // Write style for screen2_air_detail, Part: LV_PART_MAIN, State:
  // LV_STATE_CHECKED.
  lv_obj_set_style_image_recolor_opa(ui->screen2_air_detail, 0,
                                     LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_image_opa(ui->screen2_air_detail, 255,
                             LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_text_color(ui->screen2_air_detail, lv_color_hex(0xFF33FF),
                              LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_text_font(ui->screen2_air_detail,
                             &lv_font_montserratMedium_12,
                             LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_text_opa(ui->screen2_air_detail, 255,
                            LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_shadow_width(ui->screen2_air_detail, 0,
                                LV_PART_MAIN | LV_STATE_CHECKED);

  // Write style for screen2_air_detail, Part: LV_PART_MAIN, State:
  // LV_IMAGEBUTTON_STATE_RELEASED.
  lv_obj_set_style_image_recolor_opa(
      ui->screen2_air_detail, 0, LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);
  lv_obj_set_style_image_opa(ui->screen2_air_detail, 255,
                             LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);

  // Write codes screen2_temperature_display
  ui->screen2_temperature_display = lv_label_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_temperature_display, 136, 286);
  lv_obj_set_size(ui->screen2_temperature_display, 40, 22);
  lv_label_set_text(ui->screen2_temperature_display, "26");
  lv_label_set_long_mode(ui->screen2_temperature_display, LV_LABEL_LONG_WRAP);

  // Write style for screen2_temperature_display, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_border_width(ui->screen2_temperature_display, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_temperature_display, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_temperature_display,
                              lv_color_hex(0x000000),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_temperature_display,
                             &lv_font_montserratMedium_17,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_temperature_display, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_letter_space(ui->screen2_temperature_display, 0,
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_line_space(ui->screen2_temperature_display, 0,
                                   LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_temperature_display,
                              LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ui->screen2_temperature_display, 0,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_top(ui->screen2_temperature_display, 3,
                           LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_right(ui->screen2_temperature_display, 0,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_bottom(ui->screen2_temperature_display, 0,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_left(ui->screen2_temperature_display, 0,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_temperature_display, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_air_speed
  ui->screen2_air_speed = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_air_speed, 145, 315);
  lv_obj_set_size(ui->screen2_air_speed, 30, 30);
  ui->screen2_air_speed_label = lv_label_create(ui->screen2_air_speed);
  lv_label_set_text(ui->screen2_air_speed_label, "????");
  lv_label_set_long_mode(ui->screen2_air_speed_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_air_speed_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_air_speed, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_air_speed_label, LV_PCT(100));

  // Write style for screen2_air_speed, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_air_speed, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_air_speed, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_air_speed, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_air_speed, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_air_speed, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_air_speed, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_air_speed, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_air_speed,
                             &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_air_speed, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_air_speed, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_lignt
  ui->screen2_lignt = lv_image_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_lignt, 71, 373);
  lv_obj_set_size(ui->screen2_lignt, 63, 65);
  lv_obj_add_flag(ui->screen2_lignt, LV_OBJ_FLAG_CLICKABLE);
  lv_image_set_src(ui->screen2_lignt, &_light_RGB565A8_63x65);
  lv_image_set_pivot(ui->screen2_lignt, 50, 50);
  lv_image_set_rotation(ui->screen2_lignt, 0);

  // Write style for screen2_lignt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
  lv_obj_set_style_image_recolor_opa(ui->screen2_lignt, 0,
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_image_opa(ui->screen2_lignt, 255,
                             LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_kitchen
  ui->screen2_kitchen = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_kitchen, 145, 408);
  lv_obj_set_size(ui->screen2_kitchen, 30, 30);
  ui->screen2_kitchen_label = lv_label_create(ui->screen2_kitchen);
  lv_label_set_text(ui->screen2_kitchen_label, "????");
  lv_label_set_long_mode(ui->screen2_kitchen_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_kitchen_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_kitchen, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_kitchen_label, LV_PCT(100));

  // Write style for screen2_kitchen, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_kitchen, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_kitchen, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_kitchen, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_kitchen, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_kitchen, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_kitchen, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_kitchen, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_kitchen, &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_kitchen, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_kitchen, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_livingroom
  ui->screen2_livingroom = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_livingroom, 145, 373);
  lv_obj_set_size(ui->screen2_livingroom, 30, 30);
  ui->screen2_livingroom_label = lv_label_create(ui->screen2_livingroom);
  lv_label_set_text(ui->screen2_livingroom_label, "????");
  lv_label_set_long_mode(ui->screen2_livingroom_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_livingroom_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_livingroom, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_livingroom_label, LV_PCT(100));

  // Write style for screen2_livingroom, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_livingroom, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_livingroom, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_livingroom, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_livingroom, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_livingroom, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_livingroom, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_livingroom, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_livingroom,
                             &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_livingroom, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_livingroom, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_study
  ui->screen2_study = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_study, 184, 408);
  lv_obj_set_size(ui->screen2_study, 30, 30);
  ui->screen2_study_label = lv_label_create(ui->screen2_study);
  lv_label_set_text(ui->screen2_study_label, "?鷿");
  lv_label_set_long_mode(ui->screen2_study_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_study_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_study, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_study_label, LV_PCT(100));

  // Write style for screen2_study, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_study, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_study, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_study, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_study, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_study, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_study, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_study, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_study, &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_study, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_study, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_bashroom
  ui->screen2_bashroom = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_bashroom, 184, 373);
  lv_obj_set_size(ui->screen2_bashroom, 30, 30);
  ui->screen2_bashroom_label = lv_label_create(ui->screen2_bashroom);
  lv_label_set_text(ui->screen2_bashroom_label, "????");
  lv_label_set_long_mode(ui->screen2_bashroom_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_bashroom_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_bashroom, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_bashroom_label, LV_PCT(100));

  // Write style for screen2_bashroom, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_bashroom, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_bashroom, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_bashroom, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_bashroom, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_bashroom, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_bashroom, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_bashroom, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_bashroom, &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_bashroom, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_bashroom, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_light_mode
  ui->screen2_light_mode = lv_button_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_light_mode, 223, 408);
  lv_obj_set_size(ui->screen2_light_mode, 30, 30);
  ui->screen2_light_mode_label = lv_label_create(ui->screen2_light_mode);
  lv_label_set_text(ui->screen2_light_mode_label, "???");
  lv_label_set_long_mode(ui->screen2_light_mode_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_light_mode_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_light_mode, 0, LV_STATE_DEFAULT);
  lv_obj_set_width(ui->screen2_light_mode_label, LV_PCT(100));

  // Write style for screen2_light_mode, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_bg_opa(ui->screen2_light_mode, 255,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_color(ui->screen2_light_mode, lv_color_hex(0x2195f6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_grad_dir(ui->screen2_light_mode, LV_GRAD_DIR_NONE,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ui->screen2_light_mode, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ui->screen2_light_mode, 5,
                          LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_light_mode, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ui->screen2_light_mode, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_light_mode,
                             &lv_font_montserratMedium_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_light_mode, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_light_mode, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write codes screen2_light_detail
  ui->screen2_light_detail = lv_imagebutton_create(ui->screen2);
  lv_obj_set_pos(ui->screen2_light_detail, 221, 373);
  lv_obj_set_size(ui->screen2_light_detail, 32, 30);
  lv_imagebutton_set_src(ui->screen2_light_detail,
                         LV_IMAGEBUTTON_STATE_RELEASED, &_detail_RGB565A8_32x30,
                         NULL, NULL);
  ui->screen2_light_detail_label = lv_label_create(ui->screen2_light_detail);
  lv_label_set_text(ui->screen2_light_detail_label, "");
  lv_label_set_long_mode(ui->screen2_light_detail_label, LV_LABEL_LONG_WRAP);
  lv_obj_align(ui->screen2_light_detail_label, LV_ALIGN_CENTER, 0, 0);
  lv_obj_set_style_pad_all(ui->screen2_light_detail, 0, LV_STATE_DEFAULT);

  // Write style for screen2_light_detail, Part: LV_PART_MAIN, State:
  // LV_STATE_DEFAULT.
  lv_obj_set_style_text_color(ui->screen2_light_detail, lv_color_hex(0x000000),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_font(ui->screen2_light_detail,
                             &lv_font_montserratMedium_12,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_opa(ui->screen2_light_detail, 255,
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ui->screen2_light_detail, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_shadow_width(ui->screen2_light_detail, 0,
                                LV_PART_MAIN | LV_STATE_DEFAULT);

  // Write style for screen2_light_detail, Part: LV_PART_MAIN, State:
  // LV_STATE_PRESSED.
  lv_obj_set_style_image_recolor_opa(ui->screen2_light_detail, 0,
                                     LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_image_opa(ui->screen2_light_detail, 255,
                             LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_text_color(ui->screen2_light_detail, lv_color_hex(0xFF33FF),
                              LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_text_font(ui->screen2_light_detail,
                             &lv_font_montserratMedium_12,
                             LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_text_opa(ui->screen2_light_detail, 255,
                            LV_PART_MAIN | LV_STATE_PRESSED);
  lv_obj_set_style_shadow_width(ui->screen2_light_detail, 0,
                                LV_PART_MAIN | LV_STATE_PRESSED);

  // Write style for screen2_light_detail, Part: LV_PART_MAIN, State:
  // LV_STATE_CHECKED.
  lv_obj_set_style_image_recolor_opa(ui->screen2_light_detail, 0,
                                     LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_image_opa(ui->screen2_light_detail, 255,
                             LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_text_color(ui->screen2_light_detail, lv_color_hex(0xFF33FF),
                              LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_text_font(ui->screen2_light_detail,
                             &lv_font_montserratMedium_12,
                             LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_text_opa(ui->screen2_light_detail, 255,
                            LV_PART_MAIN | LV_STATE_CHECKED);
  lv_obj_set_style_shadow_width(ui->screen2_light_detail, 0,
                                LV_PART_MAIN | LV_STATE_CHECKED);

  // Write style for screen2_light_detail, Part: LV_PART_MAIN, State:
  // LV_IMAGEBUTTON_STATE_RELEASED.
  lv_obj_set_style_image_recolor_opa(ui->screen2_light_detail, 0,
                                     LV_PART_MAIN |
                                         LV_IMAGEBUTTON_STATE_RELEASED);
  lv_obj_set_style_image_opa(ui->screen2_light_detail, 255,
                             LV_PART_MAIN | LV_IMAGEBUTTON_STATE_RELEASED);

  // The custom code of screen2.

  // ?????????????????????
  lv_obj_add_event_cb(ui->screen2, screen2_swipe_right_event_cb,
                      LV_EVENT_GESTURE, NULL);

  // Update current screen layout.
  lv_obj_update_layout(ui->screen2);
}

/* =======================================================
 * ???2????????? - ?л??????1
 * ======================================================= */
static void screen2_swipe_right_event_cb(lv_event_t *e) {
  lv_indev_t *indev = lv_indev_get_act();
  lv_dir_t dir = lv_indev_get_gesture_dir(indev);

  if (dir == LV_DIR_RIGHT) {
    // ????????????
    lv_scr_load_anim(guider_ui.screen, LV_SCR_LOAD_ANIM_MOVE_RIGHT, 300, 0,
                     false);
  }
}
