#ifndef _NETWORK_H_

#define _NETWORK_H_

#include "esp_err.h"
#include <stdbool.h>

// 替换为你家的 WiFi 账号密码

#define WIFI_SSID "gogogo"

#define WIFI_PASS "Gts911r8"

// 替换为你自己的心知天气 API 私钥 和 拼音城市名

#define SENIVERSE_API_KEY "S8IyIdHI-81zFz7sm" // 比如 "Sabcdefg12345"

#define LOCATION "luoyang" // 城市拼音，比如 "beijing"

/**
 * @brief 初始化 WiFi 并在后台连接，不阻塞调用者
 */
void wifi_init_sta(void);

/**

 * @brief 初始化 NTP 服务器，同步网络时间

 */

void time_sync_init(void);

/**
 * @brief 通过 HTTP API 获取天气数据
 */
void weather_get_data(void);

// 天气数据缓存读取接口，供 custom.c 使用
int network_get_weather_temp(void);
int network_get_weather_humidity(void);
int network_get_weather_code(void);
const char *network_get_weather_desc(void);
const char *network_get_weather_city(void);
bool network_is_weather_updated(void);

#endif