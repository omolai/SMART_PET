#include "custom.h"
#include "config.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lvgl.h"
#include "mqtt.h"
#include "network.h"
#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>

// 引入所有天气图片资源
extern const lv_img_dsc_t _weather_sunny_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_cloudy_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_overcast_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_light_rain_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_drizzle_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_showers_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_rain_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_heavy_rain_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_thundershower_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_storm_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_thunder_hail_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_freezing_rain_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_sleet_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_light_snow_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_medium_snow_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_heavy_snow_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_blizzard_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_snow_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_foggy_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_haze_RGB565A8_118x105;
extern const lv_img_dsc_t _weather_sandstorm_RGB565A8_118x105;

// 引入宠物表情图片资源
extern const lv_img_dsc_t _happy_ox_RGB565A8_100x100;
extern const lv_img_dsc_t _perplexed_ox_RGB565A8_100x100;

// WiFi 状态缓存
static bool wifi_connected = false;
static char wifi_ip_str[32] = {0};
static bool wifi_status_changed = false;

// 蓝牙状态缓存
static bool ble_connected = false;
static char ble_mac_str[32] = {0};
static bool ble_status_changed = false;

// 空调状态变化标志
static bool ac_status_changed = false;
// 灯光状态变化标志
static bool light_status_changed = false;
// 风扇状态变化标志
static bool fan_status_changed = false;
// 窗帘状态变化标志
static bool curtain_status_changed = false;

// 提示信息缓存
static char pending_hint[64] = {0};
static bool hint_pending = false;

// 宠物表情相关变量
static lv_ui *guider_ui_p = NULL;
static int pet_emotion_index = 0;
static const lv_img_dsc_t *pet_emotions[] = {&_happy_ox_RGB565A8_100x100,
                                             &_perplexed_ox_RGB565A8_100x100};
static int pet_emotion_count = sizeof(pet_emotions) / sizeof(pet_emotions[0]);

// ========== 设备状态变量（全局，供外部访问） ==========
int ac_temperature = 26;
int ac_mode = 0;  // 0:制冷 1:制热 2:送风 3:除湿
int ac_speed = 1; // 0:低 1:中 2:高 3:自动
bool ac_power = false;

bool light_kitchen = false;
bool light_livingroom = false;
bool light_study = false;
bool light_toilet = false;
int light_mode = 0;

int curtain_position = 50;

bool fan_power = false;
int fan_speed = 1;
int fan_mode = 0;

// ========== 前向声明 ==========
static void ac_show_hint(const char *text);

/* =======================================================
 * 根据天气code获取对应的图片资源
 * 心知天气API代码对照表：
 * 0-3: 晴/多云, 4-9: 阴/雨, 10-20: 大雨/暴雨,
 * 21-25: 雪, 26-29: 沙尘, 30-31: 大风, 32-36: 台风
 * ======================================================= */
static const lv_img_dsc_t *get_weather_image_by_code(int code) {
  switch (code) {
  case 0:
  case 1:
  case 2:
  case 3:
    return &_weather_sunny_RGB565A8_118x105;
  case 4:
  case 5:
    return &_weather_cloudy_RGB565A8_118x105;
  case 6:
  case 7:
  case 8:
    return &_weather_overcast_RGB565A8_118x105;
  case 9:
    return &_weather_drizzle_RGB565A8_118x105;
  case 10:
    return &_weather_showers_RGB565A8_118x105;
  case 11:
  case 12:
    return &_weather_rain_RGB565A8_118x105;
  case 13:
  case 14:
  case 15:
    return &_weather_heavy_rain_RGB565A8_118x105;
  case 16:
  case 17:
  case 18:
    return &_weather_thundershower_RGB565A8_118x105;
  case 19:
    return &_weather_storm_RGB565A8_118x105;
  case 20:
    return &_weather_thunder_hail_RGB565A8_118x105;
  case 21:
  case 22:
  case 23:
    return &_weather_freezing_rain_RGB565A8_118x105;
  case 24:
  case 25:
    return &_weather_sleet_RGB565A8_118x105;
  case 26:
  case 27:
  case 28:
    return &_weather_light_snow_RGB565A8_118x105;
  case 29:
    return &_weather_medium_snow_RGB565A8_118x105;
  case 30:
    return &_weather_heavy_snow_RGB565A8_118x105;
  case 31:
    return &_weather_blizzard_RGB565A8_118x105;
  case 32:
  case 33:
  case 34:
  case 35:
  case 36:
    return &_weather_sandstorm_RGB565A8_118x105;
  default:
    // 根据文字描述判断
    return NULL;
  }
}

/* =======================================================
 * 1. 真实时间同步定时器回调 (每秒执行一次)
 * ======================================================= */
static void sync_time_timer_cb(lv_timer_t *timer) {
  time_t now;
  struct tm timeinfo;
  time(&now);
  localtime_r(&now, &timeinfo);

  // 判断 SNTP 是否已经获取到了真实时间（年份大于 2020）
  if (timeinfo.tm_year > (2020 - 1900)) {
    // 动态更新日期标签
    if (guider_ui.screen_datetext) {
      lv_label_set_text_fmt(guider_ui.screen_datetext, "%04d/%02d/%02d",
                            timeinfo.tm_year + 1900, timeinfo.tm_mon + 1,
                            timeinfo.tm_mday);
    }

    // 动态更新星期标签
    if (guider_ui.screen_week) {
      const char *week_days[] = {"Sun", "Mon", "Tue", "Wed",
                                 "Thu", "Fri", "Sat"};
      lv_label_set_text(guider_ui.screen_week, week_days[timeinfo.tm_wday]);
    }

    // 直接更新数字时钟显示
    if (guider_ui.screen_digital_clock) {
      lv_label_set_text_fmt(guider_ui.screen_digital_clock, "%02d:%02d",
                            timeinfo.tm_hour, timeinfo.tm_min);
    }
  }

  // 检查 WiFi 状态变化并更新 UI
  if (wifi_status_changed) {
    wifi_status_changed = false;
    if (guider_ui.screen_wifi) {
      if (wifi_connected) {
        lv_obj_remove_flag(guider_ui.screen_wifi, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_image_opa(guider_ui.screen_wifi, 255, 0);
      } else {
        lv_obj_add_flag(guider_ui.screen_wifi, LV_OBJ_FLAG_HIDDEN);
      }
    }
    if (guider_ui.screen_WiFi_IP) {
      if (wifi_connected) {
        lv_obj_remove_flag(guider_ui.screen_WiFi_IP, LV_OBJ_FLAG_HIDDEN);
        lv_label_set_text_fmt(guider_ui.screen_WiFi_IP, "IP:%s", wifi_ip_str);
      } else {
        lv_obj_add_flag(guider_ui.screen_WiFi_IP, LV_OBJ_FLAG_HIDDEN);
      }
    }
  }

  // 检查蓝牙状态变化并更新 UI
  if (ble_status_changed) {
    ble_status_changed = false;
    if (guider_ui.screen_ble) {
      if (ble_connected) {
        lv_obj_remove_flag(guider_ui.screen_ble, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_image_opa(guider_ui.screen_ble, 255, 0);
      } else {
        lv_obj_add_flag(guider_ui.screen_ble, LV_OBJ_FLAG_HIDDEN);
      }
    }
    if (guider_ui.screen_BLE_MAC) {
      if (ble_connected) {
        lv_obj_remove_flag(guider_ui.screen_BLE_MAC, LV_OBJ_FLAG_HIDDEN);
        lv_label_set_text(guider_ui.screen_BLE_MAC, ble_mac_str);
      } else {
        lv_obj_add_flag(guider_ui.screen_BLE_MAC, LV_OBJ_FLAG_HIDDEN);
      }
    }
  }

  // 检查空调状态变化并更新 UI（在 LVGL 任务上下文中安全处理）
  if (ac_status_changed) {
    ac_status_changed = false;
    // 更新空调温度显示
    if (guider_ui.screen_temperature_display) {
      lv_label_set_text_fmt(guider_ui.screen_temperature_display, "%d",
                            ac_temperature);
    }
  }

  // 检查窗帘状态变化并更新 UI
  if (curtain_status_changed) {
    curtain_status_changed = false;
    if (guider_ui.screen_curtain_curtail) {
      lv_slider_set_value(guider_ui.screen_curtain_curtail, curtain_position,
                          LV_ANIM_OFF);
    }
  }

  // 检查是否有待显示的提示信息
  if (hint_pending) {
    hint_pending = false;
    ac_show_hint(pending_hint);
  }

  // 检查天气数据是否有更新，在 LVGL 任务上下文中安全更新 UI
  if (network_is_weather_updated()) {
    ui_update_weather(network_get_weather_temp(),
                      network_get_weather_humidity(),
                      network_get_weather_desc(), network_get_weather_city(),
                      network_get_weather_code());
  }
}

/* =======================================================
 * 2. 供外部调用的 API：更新天气数据与图标
 * ======================================================= */
void ui_update_weather(int temp, int humidity, const char *weather_desc,
                       const char *city, int weather_code) {
  if (guider_ui.screen_Temperature_txt) {
    lv_label_set_text_fmt(guider_ui.screen_Temperature_txt, "%d°C", temp);
  }
  if (guider_ui.screen_Humidity_txt) {
    lv_label_set_text_fmt(guider_ui.screen_Humidity_txt, "%d%%", humidity);
  }
  if (guider_ui.screen_weatherdesc) {
    lv_label_set_text(guider_ui.screen_weatherdesc, weather_desc);
  }
  if (guider_ui.screen_weathertxt) {
    lv_label_set_text_fmt(guider_ui.screen_weathertxt, "%d°C", temp);
  }
  if (guider_ui.screen_city) {
    lv_label_set_text(guider_ui.screen_city, city);
  }

  // 根据天气code动态切换图标
  if (guider_ui.screen_weather) {
    const lv_img_dsc_t *weather_img = get_weather_image_by_code(weather_code);

    if (weather_img) {
      lv_image_set_src(guider_ui.screen_weather, weather_img);
    } else {
      // 如果code不匹配，根据文字描述判断
      if (strstr(weather_desc, "晴")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_sunny_RGB565A8_118x105);
      } else if (strstr(weather_desc, "多云")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_cloudy_RGB565A8_118x105);
      } else if (strstr(weather_desc, "阴")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_overcast_RGB565A8_118x105);
      } else if (strstr(weather_desc, "小雨") || strstr(weather_desc, "阵雨")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_light_rain_RGB565A8_118x105);
      } else if (strstr(weather_desc, "雨")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_rain_RGB565A8_118x105);
      } else if (strstr(weather_desc, "雪")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_snow_RGB565A8_118x105);
      } else if (strstr(weather_desc, "雾")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_foggy_RGB565A8_118x105);
      } else if (strstr(weather_desc, "霾")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_haze_RGB565A8_118x105);
      } else if (strstr(weather_desc, "沙")) {
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_sandstorm_RGB565A8_118x105);
      } else {
        // 默认显示晴天
        lv_image_set_src(guider_ui.screen_weather,
                         &_weather_sunny_RGB565A8_118x105);
      }
    }
  }
}

/* =======================================================
 * 3. 供外部调用的 API：更新 WiFi 状态
 * ======================================================= */
void ui_update_wifi_status(bool is_connected, const char *ip) {
  wifi_connected = is_connected;
  if (ip) {
    strncpy(wifi_ip_str, ip, sizeof(wifi_ip_str) - 1);
    wifi_ip_str[sizeof(wifi_ip_str) - 1] = '\0';
  }
  wifi_status_changed = true;
}

/* =======================================================
 * 4. 供外部调用的 API：更新 蓝牙 状态
 * ======================================================= */
void ui_update_ble_status(bool is_connected, const char *mac) {
  ble_connected = is_connected;
  if (mac) {
    strncpy(ble_mac_str, mac, sizeof(ble_mac_str) - 1);
    ble_mac_str[sizeof(ble_mac_str) - 1] = '\0';
  }
  ble_status_changed = true;
}

/* =======================================================
 * 空调遥控弹窗相关
 * ======================================================= */
static lv_obj_t *ac_popup = NULL;
static lv_obj_t *ac_temp_label = NULL;
static lv_obj_t *ac_mode_label = NULL;
static lv_obj_t *ac_speed_label = NULL;
static lv_obj_t *ac_power_btn = NULL;
static lv_obj_t *ac_power_label = NULL;

// 第二页空调控制提示标签
static lv_obj_t *ac_hint_label = NULL;

static const char *ac_mode_names[] = {"制冷", "制热", "送风", "除湿"};
static const char *ac_speed_names[] = {"低风", "中风", "高风", "自动"};

/* =======================================================
 * 灯光控制相关
 * ======================================================= */
static const char *light_mode_names[] = {"正常", "柔和", "明亮"};

/* =======================================================
 * 窗帘控制相关
 * ======================================================= */

/* =======================================================
 * 风扇控制相关
 * ======================================================= */
static const char *fan_speed_names[] = {"低风", "中风", "高风"};
static const char *fan_mode_names[] = {"正常", "睡眠", "自然风"};

static void ac_update_display(void) {
  if (ac_temp_label) {
    lv_label_set_text_fmt(ac_temp_label, "%d°C", ac_temperature);
  }
  // 同步更新第二页主界面的温度显示
  if (guider_ui.screen_temperature_display) {
    lv_label_set_text_fmt(guider_ui.screen_temperature_display, "%d",
                          ac_temperature);
  }
  if (ac_mode_label) {
    lv_label_set_text_fmt(ac_mode_label, "模式: %s", ac_mode_names[ac_mode]);
  }
  if (ac_speed_label) {
    lv_label_set_text_fmt(ac_speed_label, "风速: %s", ac_speed_names[ac_speed]);
  }
  if (ac_power_label) {
    lv_label_set_text(ac_power_label, ac_power ? "关闭" : "开启");
  }
  if (ac_power_btn) {
    lv_obj_set_style_bg_color(ac_power_btn,
                              ac_power ? lv_color_hex(0xe74c3c)
                                       : lv_color_hex(0x27ae60),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_invalidate(ac_power_btn);
  }
}

static void ac_btn_event_cb(lv_event_t *e) {
  (void)lv_event_get_target(e);
  int id = (int)(intptr_t)lv_event_get_user_data(e);

  switch (id) {
  case 0: // 温度+
    if (ac_power && ac_temperature < 30)
      ac_temperature++;
    break;
  case 1: // 温度-
    if (ac_power && ac_temperature > 16)
      ac_temperature--;
    break;
  case 2: // 模式切换
    if (ac_power)
      ac_mode = (ac_mode + 1) % 4;
    break;
  case 3: // 风速切换
    if (ac_power)
      ac_speed = (ac_speed + 1) % 4;
    break;
  case 4: // 开关
    ac_power = !ac_power;
    break;
  case 5: // 关闭弹窗
    if (ac_popup) {
      lv_obj_delete(ac_popup);
      ac_popup = NULL;
    }
    return;
  }
  ac_update_display();
  mqtt_report_ac_status();
}

static void ac_popup_create(void) {
  if (ac_popup)
    return;

  // 创建半透明遮罩层
  ac_popup = lv_obj_create(lv_screen_active());
  lv_obj_set_size(ac_popup, 320, 480);
  lv_obj_set_pos(ac_popup, 0, 0);
  lv_obj_set_style_bg_color(ac_popup, lv_color_hex(0x000000),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ac_popup, 180, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_all(ac_popup, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(ac_popup, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ac_popup, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  // 创建白色弹窗面板
  lv_obj_t *panel = lv_obj_create(ac_popup);
  lv_obj_set_size(panel, 290, 420);
  lv_obj_center(panel);
  lv_obj_set_style_bg_color(panel, lv_color_hex(0xffffff),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(panel, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(panel, 15, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_all(panel, 10, LV_PART_MAIN | LV_STATE_DEFAULT);

  // 标题
  lv_obj_t *title = lv_label_create(panel);
  lv_label_set_text(title, "空调遥控");
  lv_obj_set_style_text_font(title, &lv_font_GongFanLiZhongYuan_25,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(title, lv_color_hex(0x333333),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  // 微调标题垂直位置
  lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 15);

  // 温度显示（大字体）
  ac_temp_label = lv_label_create(panel);
  lv_label_set_text_fmt(ac_temp_label, "%d°C", ac_temperature);
  lv_obj_set_style_text_font(ac_temp_label, &lv_font_montserratMedium_100,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ac_temp_label, lv_color_hex(0x2195f6),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  // 拉大标题与温度间距
  lv_obj_align(ac_temp_label, LV_ALIGN_TOP_MID, 0, 55);

  // ========== 温度调节区 ==========
  lv_obj_t *temp_cont = lv_obj_create(panel);
  lv_obj_set_size(temp_cont, 240, 50);
  // 下移调节区，留白更舒服
  lv_obj_align(temp_cont, LV_ALIGN_TOP_MID, 0, 160);
  lv_obj_set_style_bg_opa(temp_cont, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_border_width(temp_cont, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_pad_all(temp_cont, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

  // 温度减按钮
  lv_obj_t *btn_minus = lv_button_create(temp_cont);
  lv_obj_set_size(btn_minus, 70, 44);
  lv_obj_align(btn_minus, LV_ALIGN_LEFT_MID, 0, 0);
  lv_obj_set_style_bg_color(btn_minus, lv_color_hex(0x3498db),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(btn_minus, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_add_event_cb(btn_minus, ac_btn_event_cb, LV_EVENT_CLICKED,
                      (void *)(intptr_t)1);
  lv_obj_t *lbl_minus = lv_label_create(btn_minus);
  lv_label_set_text(lbl_minus, "-");
  lv_obj_set_style_text_font(lbl_minus, &lv_font_montserratMedium_30,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(lbl_minus, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_center(lbl_minus);

  // 温度加按钮
  lv_obj_t *btn_plus = lv_button_create(temp_cont);
  lv_obj_set_size(btn_plus, 70, 44);
  lv_obj_align(btn_plus, LV_ALIGN_RIGHT_MID, 0, 0);
  lv_obj_set_style_bg_color(btn_plus, lv_color_hex(0x3498db),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(btn_plus, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_add_event_cb(btn_plus, ac_btn_event_cb, LV_EVENT_CLICKED,
                      (void *)(intptr_t)0);
  lv_obj_t *lbl_plus = lv_label_create(btn_plus);
  lv_label_set_text(lbl_plus, "+");
  lv_obj_set_style_text_font(lbl_plus, &lv_font_montserratMedium_30,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(lbl_plus, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_center(lbl_plus);

  // ========== 模式区（左侧） ==========
  // 模式显示标签
  ac_mode_label = lv_label_create(panel);
  lv_label_set_text_fmt(ac_mode_label, "模式: %s", ac_mode_names[ac_mode]);
  lv_obj_set_style_text_font(ac_mode_label, &lv_font_GongFanLiZhongYuan_25,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ac_mode_label, lv_color_hex(0x555555),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  // 整体下移，和温度区拉开距离
  lv_obj_align(ac_mode_label, LV_ALIGN_TOP_LEFT, 15, 220);

  // 模式切换按钮
  lv_obj_t *btn_mode = lv_button_create(panel);
  lv_obj_set_size(btn_mode, 110, 44);
  lv_obj_align(btn_mode, LV_ALIGN_TOP_LEFT, 10, 253);
  lv_obj_set_style_bg_color(btn_mode, lv_color_hex(0x9b59b6),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(btn_mode, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_add_event_cb(btn_mode, ac_btn_event_cb, LV_EVENT_CLICKED,
                      (void *)(intptr_t)2);
  lv_obj_t *lbl_mode = lv_label_create(btn_mode);
  lv_label_set_text(lbl_mode, "切换模式");
  lv_obj_set_style_text_font(lbl_mode, &lv_font_GongFanLiZhongYuan_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(lbl_mode, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_center(lbl_mode);

  // ========== 风速区（右侧） ==========
  // 风速显示标签（和左侧模式严格水平对齐）
  ac_speed_label = lv_label_create(panel);
  lv_label_set_text_fmt(ac_speed_label, "风速: %s", ac_speed_names[ac_speed]);
  lv_obj_set_style_text_font(ac_speed_label, &lv_font_GongFanLiZhongYuan_25,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ac_speed_label, lv_color_hex(0x555555),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_align(ac_speed_label, LV_ALIGN_TOP_RIGHT, -15, 220);

  // 风速切换按钮（和左侧模式按钮严格水平对齐）
  lv_obj_t *btn_speed = lv_button_create(panel);
  lv_obj_set_size(btn_speed, 110, 44);
  lv_obj_align(btn_speed, LV_ALIGN_TOP_RIGHT, -10, 253);
  lv_obj_set_style_bg_color(btn_speed, lv_color_hex(0xf39c12),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(btn_speed, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_add_event_cb(btn_speed, ac_btn_event_cb, LV_EVENT_CLICKED,
                      (void *)(intptr_t)3);
  lv_obj_t *lbl_speed = lv_label_create(btn_speed);
  lv_label_set_text(lbl_speed, "切换风速");
  lv_obj_set_style_text_font(lbl_speed, &lv_font_GongFanLiZhongYuan_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(lbl_speed, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_center(lbl_speed);

  // ========== 底部按钮区 ==========
  // 开关按钮 下移，底部留白均匀
  ac_power_btn = lv_button_create(panel);
  lv_obj_set_size(ac_power_btn, 120, 45);
  lv_obj_align(ac_power_btn, LV_ALIGN_TOP_LEFT, 10, 310);
  lv_obj_set_style_bg_color(
      ac_power_btn, ac_power ? lv_color_hex(0xe74c3c) : lv_color_hex(0x27ae60),
      LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(ac_power_btn, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_add_event_cb(ac_power_btn, ac_btn_event_cb, LV_EVENT_CLICKED,
                      (void *)(intptr_t)4);
  ac_power_label = lv_label_create(ac_power_btn);
  lv_label_set_text(ac_power_label, ac_power ? "关闭" : "开启");
  lv_obj_set_style_text_font(ac_power_label, &lv_font_GongFanLiZhongYuan_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ac_power_label, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_center(ac_power_label);

  // 关闭弹窗按钮 与左侧开关水平对齐
  lv_obj_t *btn_close = lv_button_create(panel);
  lv_obj_set_size(btn_close, 120, 45);
  lv_obj_align(btn_close, LV_ALIGN_TOP_RIGHT, -10, 310);
  lv_obj_set_style_bg_color(btn_close, lv_color_hex(0x7f8c8d),
                            LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_radius(btn_close, 10, LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_add_event_cb(btn_close, ac_btn_event_cb, LV_EVENT_CLICKED,
                      (void *)(intptr_t)5);
  lv_obj_t *lbl_close = lv_label_create(btn_close);
  lv_label_set_text(lbl_close, "返回");
  lv_obj_set_style_text_font(lbl_close, &lv_font_GongFanLiZhongYuan_14,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(lbl_close, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_center(lbl_close);

  // 初始化显示当前状态
  ac_update_display();
}

static void ac_hint_label_create(void) {
  if (ac_hint_label)
    return;

  lv_obj_t *active_screen = lv_screen_active();
  if (!active_screen)
    return;

  ac_hint_label = lv_label_create(active_screen);
  lv_obj_set_size(ac_hint_label, 280, 30);
  lv_obj_set_pos(ac_hint_label, 20, 440);
  lv_label_set_text(ac_hint_label, "");
  lv_obj_set_style_text_font(ac_hint_label, &lv_font_GongFanLiZhongYuan_25,
                             LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_color(ac_hint_label, lv_color_hex(0x666666),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_text_align(ac_hint_label, LV_TEXT_ALIGN_CENTER,
                              LV_PART_MAIN | LV_STATE_DEFAULT);
  lv_obj_set_style_bg_opa(ac_hint_label, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static lv_timer_t *ac_hint_timer = NULL;

static void ac_hint_timer_cb(lv_timer_t *timer) {
  if (ac_hint_label) {
    lv_obj_add_flag(ac_hint_label, LV_OBJ_FLAG_HIDDEN);
  }
  lv_timer_del(timer);
  ac_hint_timer = NULL;
}

static void ac_show_hint(const char *text) {
  if (!ac_hint_label)
    ac_hint_label_create();
  if (!ac_hint_label)
    return;

  lv_label_set_text(ac_hint_label, text);
  lv_obj_clear_flag(ac_hint_label, LV_OBJ_FLAG_HIDDEN);

  if (ac_hint_timer) {
    lv_timer_del(ac_hint_timer);
    ac_hint_timer = NULL;
  }

  ac_hint_timer = lv_timer_create(ac_hint_timer_cb, 2000, NULL);
}

static void ac_page_btn_event_cb(lv_event_t *e) {
  (void)lv_event_get_target(e);
  int id = (int)(intptr_t)lv_event_get_user_data(e);
  static char hint_buf[32];

  switch (id) {
  case 0: // 温度+
    if (ac_power && ac_temperature < 30) {
      ac_temperature++;
      ac_update_display();
      mqtt_report_ac_status();
    }
    break;
  case 1: // 温度-
    if (ac_power && ac_temperature > 16) {
      ac_temperature--;
      ac_update_display();
      mqtt_report_ac_status();
    }
    break;
  case 2: // 空调开关
    ac_power = !ac_power;
    ac_update_display();
    if (ac_power) {
      ac_show_hint("空调已打开");
    } else {
      ac_show_hint("空调已关闭");
    }
    mqtt_report_ac_status();
    break;
  case 3: // 风速切换
    if (ac_power) {
      ac_speed = (ac_speed + 1) % 4;
      lv_snprintf(hint_buf, sizeof(hint_buf), "风速: %s",
                  ac_speed_names[ac_speed]);
      ac_show_hint(hint_buf);
      mqtt_report_ac_status();
    } else {
      ac_show_hint("请先打开空调");
    }
    break;
  }
}

/* =======================================================
 * 灯光控制事件处理
 * ======================================================= */
static void light_btn_event_cb(lv_event_t *e) {
  int id = (int)(intptr_t)lv_event_get_user_data(e);
  static char hint_buf[32];

  switch (id) {
  case 0: // 厨房灯
    light_kitchen = !light_kitchen;
    lv_snprintf(hint_buf, sizeof(hint_buf), "厨房灯: %s",
                light_kitchen ? "已打开" : "已关闭");
    ac_show_hint(hint_buf);
    mqtt_report_light_status();
    break;
  case 1: // 客厅灯
    light_livingroom = !light_livingroom;
    lv_snprintf(hint_buf, sizeof(hint_buf), "客厅灯: %s",
                light_livingroom ? "已打开" : "已关闭");
    ac_show_hint(hint_buf);
    mqtt_report_light_status();
    break;
  case 2: // 书房灯
    light_study = !light_study;
    lv_snprintf(hint_buf, sizeof(hint_buf), "书房灯: %s",
                light_study ? "已打开" : "已关闭");
    ac_show_hint(hint_buf);
    mqtt_report_light_status();
    break;
  case 3: // 厕所灯
    light_toilet = !light_toilet;
    lv_snprintf(hint_buf, sizeof(hint_buf), "厕所灯: %s",
                light_toilet ? "已打开" : "已关闭");
    ac_show_hint(hint_buf);
    mqtt_report_light_status();
    break;
  case 4: // 灯光模式
    light_mode = (light_mode + 1) % 3;
    lv_snprintf(hint_buf, sizeof(hint_buf), "灯光模式: %s",
                light_mode_names[light_mode]);
    ac_show_hint(hint_buf);
    mqtt_report_light_status();
    break;
  }
}

/* =======================================================
 * 窗帘控制事件处理
 * ======================================================= */
static void curtain_event_cb(lv_event_t *e) {
  (void)e;
  curtain_position = lv_slider_get_value(guider_ui.screen_curtain_curtail);
  static char hint_buf[32];
  lv_snprintf(hint_buf, sizeof(hint_buf), "窗帘: %d%%", curtain_position);
  ac_show_hint(hint_buf);
  mqtt_report_curtain_status();
}

/* =======================================================
 * 风扇控制事件处理
 * ======================================================= */
static void fan_btn_event_cb(lv_event_t *e) {
  int id = (int)(intptr_t)lv_event_get_user_data(e);
  static char hint_buf[32];

  switch (id) {
  case 0: // 风扇开关
    fan_power = !fan_power;
    lv_snprintf(hint_buf, sizeof(hint_buf), "风扇: %s",
                fan_power ? "已打开" : "已关闭");
    ac_show_hint(hint_buf);
    mqtt_report_fan_status();
    break;
  case 1: // 风扇风速
    if (fan_power) {
      fan_speed = (fan_speed + 1) % 3;
      lv_snprintf(hint_buf, sizeof(hint_buf), "风速: %s",
                  fan_speed_names[fan_speed]);
      ac_show_hint(hint_buf);
      mqtt_report_fan_status();
    } else {
      ac_show_hint("请先打开风扇");
    }
    break;
  case 2: // 风扇模式
    if (fan_power) {
      fan_mode = (fan_mode + 1) % 3;
      lv_snprintf(hint_buf, sizeof(hint_buf), "模式: %s",
                  fan_mode_names[fan_mode]);
      ac_show_hint(hint_buf);
      mqtt_report_fan_status();
    } else {
      ac_show_hint("请先打开风扇");
    }
    break;
  }
}

static void ac_detail_btn_event_cb(lv_event_t *e) {
  (void)e;
  ac_popup_create();
}

/* =======================================================
 * 初始化函数 (已在 main.c 中被 setup_ui 之后调用)
 * ======================================================= */
void custom_init(lv_ui *ui) {
  // 创建一个 LVGL 定时器，每 1000 毫秒同步一次真实时间
  lv_timer_create(sync_time_timer_cb, 1000, NULL);

  // 为空调详情按钮添加点击事件
  if (ui->screen_air_detail) {
    lv_obj_add_event_cb(ui->screen_air_detail, ac_detail_btn_event_cb,
                        LV_EVENT_CLICKED, NULL);
  }

  // 初始化第二页空调温度显示
  if (ui->screen_temperature_display) {
    lv_label_set_text_fmt(ui->screen_temperature_display, "%d", ac_temperature);
  }

  // 为第二页空调控制按键添加事件回调
  if (ui->screen_Temperature_add) {
    lv_obj_add_event_cb(ui->screen_Temperature_add, ac_page_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)0);
    if (ui->screen_Temperature_add_label) {
      lv_label_set_text(ui->screen_Temperature_add_label, "+");
    }
  }
  if (ui->screen_Temperature_drop) {
    lv_obj_add_event_cb(ui->screen_Temperature_drop, ac_page_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)1);
    if (ui->screen_Temperature_drop_label) {
      lv_label_set_text(ui->screen_Temperature_drop_label, "-");
    }
  }
  if (ui->screen_air_switch) {
    lv_obj_add_event_cb(ui->screen_air_switch, ac_page_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)2);
    if (ui->screen_air_switch_label) {
      lv_label_set_text(ui->screen_air_switch_label, "开关");
    }
  }
  if (ui->screen_air_speed) {
    lv_obj_add_event_cb(ui->screen_air_speed, ac_page_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)3);
    if (ui->screen_air_speed_label) {
      lv_label_set_text(ui->screen_air_speed_label, "风速");
    }
  }

  // ========== 灯光控制事件绑定 ==========
  if (ui->screen_kitchen) {
    lv_obj_add_event_cb(ui->screen_kitchen, light_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)0);
    if (ui->screen_kitchen_label) {
      lv_label_set_text(ui->screen_kitchen_label, "厨房");
    }
  }
  if (ui->screen_livingroom) {
    lv_obj_add_event_cb(ui->screen_livingroom, light_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)1);
    if (ui->screen_livingroom_label) {
      lv_label_set_text(ui->screen_livingroom_label, "客厅");
    }
  }
  if (ui->screen_study) {
    lv_obj_add_event_cb(ui->screen_study, light_btn_event_cb, LV_EVENT_CLICKED,
                        (void *)(intptr_t)2);
    if (ui->screen_study_label) {
      lv_label_set_text(ui->screen_study_label, "书房");
    }
  }
  if (ui->screen_bashroom) {
    lv_obj_add_event_cb(ui->screen_bashroom, light_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)3);
    if (ui->screen_bashroom_label) {
      lv_label_set_text(ui->screen_bashroom_label, "厕所");
    }
  }
  if (ui->screen_light_mode) {
    lv_obj_add_event_cb(ui->screen_light_mode, light_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)4);
    if (ui->screen_light_mode_label) {
      lv_label_set_text(ui->screen_light_mode_label, "模式");
    }
  }

  // ========== 窗帘控制事件绑定 ==========
  if (ui->screen_curtain_curtail) {
    lv_obj_add_event_cb(ui->screen_curtain_curtail, curtain_event_cb,
                        LV_EVENT_VALUE_CHANGED, NULL);
  }

  // ========== 风扇控制事件绑定 ==========
  if (ui->screen_fan_switch) {
    lv_obj_add_event_cb(ui->screen_fan_switch, fan_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)0);
    if (ui->screen_fan_switch_label) {
      lv_label_set_text(ui->screen_fan_switch_label, "开关");
    }
  }
  if (ui->screen_fan_speed) {
    lv_obj_add_event_cb(ui->screen_fan_speed, fan_btn_event_cb,
                        LV_EVENT_CLICKED, (void *)(intptr_t)1);
    if (ui->screen_fan_speed_label) {
      lv_label_set_text(ui->screen_fan_speed_label, "风速");
    }
  }
  if (ui->screen_fan_mode) {
    lv_obj_add_event_cb(ui->screen_fan_mode, fan_btn_event_cb, LV_EVENT_CLICKED,
                        (void *)(intptr_t)2);
    if (ui->screen_fan_mode_label) {
      lv_label_set_text(ui->screen_fan_mode_label, "模式");
    }
  }

  // 保存 UI 指针，供后续按键切换表情时使用
  guider_ui_p = ui;
}

/* =======================================================
 * 宠物表情切换函数
 * ======================================================= */
static void switch_pet_emotion(void) {
  if (!guider_ui_p || !guider_ui_p->screen_pet) {
    return;
  }

  // 切换到下一个表情
  pet_emotion_index = (pet_emotion_index + 1) % pet_emotion_count;

  // 更新 UI
  lv_lock();
  lv_image_set_src(guider_ui_p->screen_pet, pet_emotions[pet_emotion_index]);
  lv_unlock();
}

/* =======================================================
 * 按键初始化函数
 * ======================================================= */
void pet_key_init(void) {
  // 配置 KEY0 引脚为输入，上拉模式
  gpio_config_t io_conf = {.pin_bit_mask = (1ULL << KEY0_PIN),
                           .mode = GPIO_MODE_INPUT,
                           .pull_up_en = GPIO_PULLUP_ENABLE,
                           .pull_down_en = GPIO_PULLDOWN_DISABLE,
                           .intr_type = GPIO_INTR_DISABLE};
  gpio_config(&io_conf);
}

/* =======================================================
 * 按键检测任务
 * ======================================================= */
void pet_key_task(void *pvParameters) {
  static bool key_was_pressed = false;
  static uint32_t debounce_counter = 0;
  const uint32_t debounce_delay = 20; // 20ms 防抖

  while (1) {
    // 读取按键状态（按下为低电平）
    bool key_pressed = (gpio_get_level(KEY0_PIN) == 0);

    if (key_pressed) {
      if (!key_was_pressed) {
        // 按键刚按下，开始计数
        debounce_counter = 0;
        key_was_pressed = true;
      } else {
        // 按键持续按下
        debounce_counter++;
        if (debounce_counter >= debounce_delay) {
          // 防抖时间到，触发表情切换
          switch_pet_emotion();
          // 等待按键释放，避免重复触发
          while (gpio_get_level(KEY0_PIN) == 0) {
            vTaskDelay(pdMS_TO_TICKS(10));
          }
          key_was_pressed = false;
          debounce_counter = 0;
        }
      }
    } else {
      key_was_pressed = false;
      debounce_counter = 0;
    }

    vTaskDelay(pdMS_TO_TICKS(10)); // 10ms 检测一次
  }
}

/* =======================================================
 * 空调UI更新函数
 * ======================================================= */
void ui_update_ac_power(bool power) {
  ac_power = power;
  ac_status_changed = true;
  // 记录提示信息，在 LVGL 任务里显示
  snprintf(pending_hint, sizeof(pending_hint), "空调: %s",
           power ? "已打开" : "已关闭");
  hint_pending = true;
}

void ui_update_ac_temperature(int temp) {
  if (temp >= 16 && temp <= 30) {
    ac_temperature = temp;
    ac_status_changed = true;
  }
}

void ui_update_ac_mode(int mode) {
  if (mode >= 0 && mode < 4) {
    ac_mode = mode;
    ac_status_changed = true;
    snprintf(pending_hint, sizeof(pending_hint), "空调模式: %s",
             ac_mode_names[mode]);
    hint_pending = true;
  }
}

void ui_update_ac_speed(int speed) {
  if (speed >= 0 && speed < 4) {
    ac_speed = speed;
    ac_status_changed = true;
    snprintf(pending_hint, sizeof(pending_hint), "风速: %s",
             ac_speed_names[speed]);
    hint_pending = true;
  }
}

/* =======================================================
 * 灯光UI更新函数
 * ======================================================= */
void ui_update_light_kitchen(bool on) {
  light_kitchen = on;
  light_status_changed = true;
  snprintf(pending_hint, sizeof(pending_hint), "厨房灯: %s",
           on ? "已打开" : "已关闭");
  hint_pending = true;
}

void ui_update_light_livingroom(bool on) {
  light_livingroom = on;
  light_status_changed = true;
  snprintf(pending_hint, sizeof(pending_hint), "客厅灯: %s",
           on ? "已打开" : "已关闭");
  hint_pending = true;
}

void ui_update_light_study(bool on) {
  light_study = on;
  light_status_changed = true;
  snprintf(pending_hint, sizeof(pending_hint), "书房灯: %s",
           on ? "已打开" : "已关闭");
  hint_pending = true;
}

void ui_update_light_toilet(bool on) {
  light_toilet = on;
  light_status_changed = true;
  snprintf(pending_hint, sizeof(pending_hint), "厕所灯: %s",
           on ? "已打开" : "已关闭");
  hint_pending = true;
}

void ui_update_light_mode(int mode) {
  if (mode >= 0 && mode < 3) {
    light_mode = mode;
    light_status_changed = true;
    snprintf(pending_hint, sizeof(pending_hint), "灯光模式: %s",
             light_mode_names[mode]);
    hint_pending = true;
  }
}

/* =======================================================
 * 风扇UI更新函数
 * ======================================================= */
void ui_update_fan_power(bool power) {
  fan_power = power;
  fan_status_changed = true;
  snprintf(pending_hint, sizeof(pending_hint), "风扇: %s",
           power ? "已打开" : "已关闭");
  hint_pending = true;
}

void ui_update_fan_speed(int speed) {
  if (speed >= 0 && speed < 3) {
    fan_speed = speed;
    fan_status_changed = true;
    snprintf(pending_hint, sizeof(pending_hint), "风扇风速: %s",
             fan_speed_names[speed]);
    hint_pending = true;
  }
}

void ui_update_fan_mode(int mode) {
  if (mode >= 0 && mode < 3) {
    fan_mode = mode;
    fan_status_changed = true;
    snprintf(pending_hint, sizeof(pending_hint), "风扇模式: %s",
             fan_mode_names[mode]);
    hint_pending = true;
  }
}

/* =======================================================
 * 窗帘UI更新函数
 * ======================================================= */
void ui_update_curtain_position(int pos) {
  if (pos >= 0 && pos <= 100) {
    curtain_position = pos;
    curtain_status_changed = true;
    snprintf(pending_hint, sizeof(pending_hint), "窗帘: %d%%", pos);
    hint_pending = true;
  }
}
