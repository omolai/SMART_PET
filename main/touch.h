#ifndef _TOUCH_H_
#define _TOUCH_H_

#include "lvgl.h"

// 初始化 I2C 与触摸芯片，并注册为 LVGL 的输入设备
void touch_init(lv_display_t *disp);

#endif