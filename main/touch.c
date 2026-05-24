#include "touch.h"
#include "config.h"
#include "driver/i2c.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "Touch";

#define FT6636_ADDR 0x38       // 芯片 I2C 地址
#define FT6636_REG_TOUCH 0x02  // 触控点数寄存器
#define FT6636_REG_X_HIGH 0x03 // X坐标高位寄存器

// 触摸屏数据缓存
static lv_indev_data_t touch_data = {0};
static bool touch_initialized = false;

// 在独立任务中读取触摸屏，避免阻塞LVGL主循环
static void touch_read_task(void *pvParameter)
{
    uint8_t touch_pnt_cnt;
    uint8_t reg_data[4];

    while (1)
    {
        if (!touch_initialized)
        {
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }

        // 读取当前有几个手指按下
        esp_err_t err = i2c_master_write_read_device(TP_I2C_PORT, FT6636_ADDR, (uint8_t[]){FT6636_REG_TOUCH}, 1, &touch_pnt_cnt, 1, pdMS_TO_TICKS(10));

        if (err == ESP_OK && touch_pnt_cnt > 0 && touch_pnt_cnt <= 2)
        {
            // 读取 X 和 Y 的坐标寄存器
            i2c_master_write_read_device(TP_I2C_PORT, FT6636_ADDR, (uint8_t[]){FT6636_REG_X_HIGH}, 1, reg_data, 4, pdMS_TO_TICKS(10));

            int16_t x = ((reg_data[0] & 0x0F) << 8) | reg_data[1];
            int16_t y = ((reg_data[2] & 0x0F) << 8) | reg_data[3];

            touch_data.point.x = x;
            touch_data.point.y = y;
            touch_data.state = LV_INDEV_STATE_PRESSED;
        }
        else
        {
            touch_data.state = LV_INDEV_STATE_RELEASED;
        }

        vTaskDelay(pdMS_TO_TICKS(20)); // 50Hz刷新率足够
    }
}

// LVGL 触摸读取回调函数 - 只返回缓存的数据，不执行I2C操作
static void touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    *data = touch_data;
}

void touch_init(lv_display_t *disp)
{
    // 1. 硬件复位触摸芯片
    gpio_set_direction(TP_RST, GPIO_MODE_OUTPUT);
    gpio_set_level(TP_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(TP_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(50));

    // 2. 配置 I2C 主机 (为了稳定性，降速到 100kHz)
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = TP_SDA,
        .scl_io_num = TP_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000,
    };
    ESP_ERROR_CHECK(i2c_param_config(TP_I2C_PORT, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(TP_I2C_PORT, conf.mode, 0, 0, 0));

    ESP_LOGI(TAG, "FT6636U I2C Initialized at 100kHz");

    // 3. 创建触摸屏读取任务
    xTaskCreate(touch_read_task, "touch_task", 2048, NULL, 5, NULL);

    // 4. 注册 LVGL 输入设备
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_display(indev, disp);
    lv_indev_set_read_cb(indev, touch_read_cb);

    touch_initialized = true;
}
