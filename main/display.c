#include "display.h"
#include "config.h"
#include "driver/gpio.h"
#include "esp_heap_caps.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_st7796.h"
#include "esp_log.h"
#include "lvgl.h"

static esp_lcd_panel_handle_t panel_handle = NULL;

// LVGL v9 ??????
static bool notify_lvgl_flush_ready(esp_lcd_panel_io_handle_t io,
                                    esp_lcd_panel_io_event_data_t *edata,
                                    void *user_ctx) {
  lv_display_t *disp = (lv_display_t *)user_ctx;
  lv_display_flush_ready(disp);
  return false;
}

// LVGL v9 ????
static void lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area,
                          uint8_t *px_map) {
  int x1 = area->x1;
  int y1 = area->y1;
  int x2 = area->x2;
  int y2 = area->y2;
  // ? LVGL ???????? LCD
  esp_lcd_panel_draw_bitmap(panel_handle, x1, y1, x2 + 1, y2 + 1, px_map);
}

// ????? 1??????? lv_display_t *
lv_display_t *display_init(void) {
  // 1. ?????
  gpio_set_direction(TFT_BLK, GPIO_MODE_OUTPUT);
  gpio_set_level(TFT_BLK, 1);

  // 2. ?? i80 ??
  esp_lcd_i80_bus_handle_t i80_bus = NULL;
  esp_lcd_i80_bus_config_t bus_config = {
      .clk_src = LCD_CLK_SRC_DEFAULT,
      .dc_gpio_num = TFT_DC,
      .wr_gpio_num = TFT_WR,
      .data_gpio_nums =
          {
              TFT_D0,
              TFT_D1,
              TFT_D2,
              TFT_D3,
              TFT_D4,
              TFT_D5,
              TFT_D6,
              TFT_D7,
          },
      .bus_width = 8,
      // ????? 2???????????????????????????
      .max_transfer_bytes = 320 * 100 * 2,
      .psram_trans_align = 64,
  };
  ESP_ERROR_CHECK(esp_lcd_new_i80_bus(&bus_config, &i80_bus));

  // 3. ?? Panel IO
  esp_lcd_panel_io_handle_t io_handle = NULL;
  esp_lcd_panel_io_i80_config_t io_config = {.cs_gpio_num = TFT_CE,
                                             .pclk_hz = 10 * 1000 * 1000,
                                             .trans_queue_depth = 10,
                                             .dc_levels =
                                                 {
                                                     .dc_idle_level = 0,
                                                     .dc_cmd_level = 0,
                                                     .dc_dummy_level = 0,
                                                     .dc_data_level = 1,
                                                 },
                                             .lcd_cmd_bits = 8,
                                             .lcd_param_bits = 8,
                                             // ??????8????16???????????????
                                             .flags = {
                                                 .swap_color_bytes = 1,
                                             }};
  ESP_ERROR_CHECK(esp_lcd_new_panel_io_i80(i80_bus, &io_config, &io_handle));

  // 4. ??? ST7796 ??
  esp_lcd_panel_dev_config_t panel_config = {
      .reset_gpio_num = TFT_RST,
      .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
      .bits_per_pixel = 16,
  };
  ESP_ERROR_CHECK(
      esp_lcd_new_panel_st7796(io_handle, &panel_config, &panel_handle));

  esp_lcd_panel_reset(panel_handle);
  esp_lcd_panel_init(panel_handle);

  // ????? 3?????????????
  esp_lcd_panel_mirror(panel_handle, true, false);

  esp_lcd_panel_disp_on_off(panel_handle, true);

  // 5. LVGL v9 ???
  lv_init();

  // ??????? (v9 API)
  lv_display_t *disp = lv_display_create(LCD_H_RES, LCD_V_RES);
  lv_display_set_flush_cb(disp, lvgl_flush_cb);

  // ?? IO ??
  esp_lcd_panel_io_register_event_callbacks(
      io_handle,
      &(esp_lcd_panel_io_callbacks_t){.on_color_trans_done =
                                          notify_lvgl_flush_ready},
      disp);

  // ????
  uint32_t buf_size = LCD_H_RES * LVGL_DRAW_BUF_LINES * sizeof(lv_color_t);
  void *buf = heap_caps_malloc(buf_size, MALLOC_CAP_SPIRAM);
  if (buf == NULL) {
    buf = heap_caps_malloc(buf_size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  }

  // v9 ?????
  lv_display_set_buffers(disp, buf, NULL, buf_size,
                         LV_DISPLAY_RENDER_MODE_PARTIAL);

  // ????? 4????????? main ??
  return disp;
}