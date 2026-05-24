#ifndef _CONFIG_H_

#define _CONFIG_H_



// --- TFT ST7796U 8位并口 (i8080) 引脚定义 [cite: 1, 2, 3, 10, 166] ---

#define TFT_D0 17

#define TFT_D1 16

#define TFT_D2 15

#define TFT_D3 7

#define TFT_D4 6

#define TFT_D5 5

#define TFT_D6 4

#define TFT_D7 21

#define TFT_WR 19

#define TFT_DC 20

#define TFT_CE 3 // 片选 CS

#define TFT_RST 18

#define TFT_BLK 10 // 背光控制 [cite: 7, 166]

#define TFT_RD 8   // 读引脚 [cite: 166]



// 屏幕分辨率 [cite: 166]

#define LCD_H_RES 320

#define LCD_V_RES 480



#define TP_SDA 12

#define TP_SCL 13

#define TP_RST 11

#define TP_I2C_PORT I2C_NUM_0 // 触摸屏使用 I2C 主机 0



#define RGB_PIN 14

#define KEY0_PIN 47

#define KEY1_PIN 48

#define KEY2_PIN 45



#define SCL_PIN 42

#define SDA_PIN 41



#define I2S_SDIN_PIN 40

#define I2S_SCL_PIN 39

#define I2S_LRIN_PIN 38



#define IR_IN_PIN 37

#define IR_OUT_PIN 36



// LVGL 缓存大小 (建议取屏幕高度的 1/10)

#define LVGL_DRAW_BUF_LINES 24

#endif