#include "network.h"
#include "cJSON.h"
#include "custom.h"
#include "esp_event.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_sntp.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include <string.h>

// ?????????????? custom.c ???? LVGL ????????
static int g_weather_temp = 0;
static int g_weather_humidity = 55;
static int g_weather_code = 0;
static char g_weather_desc[32] = {0};
static char g_weather_city[32] = {0};
static bool g_weather_updated = false;

int network_get_weather_temp(void) { return g_weather_temp; }
int network_get_weather_humidity(void) { return g_weather_humidity; }
int network_get_weather_code(void) { return g_weather_code; }
const char *network_get_weather_desc(void) { return g_weather_desc; }
const char *network_get_weather_city(void) { return g_weather_city; }
bool network_is_weather_updated(void) {
  bool updated = g_weather_updated;
  g_weather_updated = false;
  return updated;
}

static const char *TAG = "NETWORK";

// WiFi ?????????
static EventGroupHandle_t s_wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0

// WiFi ??????????
static void event_handler(void *arg, esp_event_base_t event_base,
                          int32_t event_id, void *event_data) {
  if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
    esp_wifi_connect();
  } else if (event_base == WIFI_EVENT &&
             event_id == WIFI_EVENT_STA_DISCONNECTED) {
    ESP_LOGI(TAG, "WiFi disconnected, retrying...");
    ui_update_wifi_status(false, NULL);
    esp_wifi_connect();
  } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
    ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
    ESP_LOGI(TAG, "Got IP: " IPSTR, IP2STR(&event->ip_info.ip));

    // ????UI???WiFi????IP???
    char ip_str[16];
    snprintf(ip_str, sizeof(ip_str), IPSTR, IP2STR(&event->ip_info.ip));
    ui_update_wifi_status(true, ip_str);

    xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
  }
}

void wifi_init_sta(void) {
  s_wifi_event_group = xEventGroupCreate();

  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  esp_netif_create_default_wifi_sta();

  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&cfg));

  esp_event_handler_instance_t instance_any_id;
  esp_event_handler_instance_t instance_got_ip;
  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL, &instance_any_id));
  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL, &instance_got_ip));

  wifi_config_t wifi_config = {
      .sta =
          {
              .ssid = WIFI_SSID,
              .password = WIFI_PASS,
              .threshold.authmode = WIFI_AUTH_WPA2_PSK,
          },
  };
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));

  // ??? WiFi ??????????????????????? USB ???????
  esp_wifi_set_ps(WIFI_PS_NONE);

  ESP_ERROR_CHECK(esp_wifi_start());

  ESP_LOGI(TAG, "WiFi connection started in background...");
  // WiFi??????????????????????????
  // UI??????????????????????????????????????
}

void time_sync_init(void) {
  ESP_LOGI(TAG, "Initializing SNTP...");
  esp_sntp_setoperatingmode(SNTP_OPMODE_POLL);
  esp_sntp_setservername(0, "pool.ntp.org");
  esp_sntp_setservername(1, "time.windows.com");
  esp_sntp_init();

  // ???????????????????????
  setenv("TZ", "CST-8", 1);
  tzset();

  // ????????????
  int retry = 0;
  const int retry_count = 10;
  while (sntp_get_sync_status() == SNTP_SYNC_STATUS_RESET &&
         ++retry < retry_count) {
    ESP_LOGI(TAG, "Waiting for system time to be set... (%d/%d)", retry,
             retry_count);
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }

  // ????????????
  time_t now;
  struct tm timeinfo;
  time(&now);
  localtime_r(&now, &timeinfo);
  ESP_LOGI(TAG, "Current time: %04d-%02d-%02d %02d:%02d:%02d",
           timeinfo.tm_year + 1900, timeinfo.tm_mon + 1, timeinfo.tm_mday,
           timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
}

static bool weather_data_fetched = false;

static void weather_retry_timer_cb(lv_timer_t *timer) {
  if (!weather_data_fetched) {
    ESP_LOGI("WEATHER", "Retrying to fetch weather data...");
    weather_get_data();
  } else {
    lv_timer_del(timer);
    ESP_LOGI("WEATHER",
             "Weather data fetched successfully, stopping retry timer");
  }
}

void weather_get_data(void) {
  char url[256];
  snprintf(url, sizeof(url),
           "http://api.seniverse.com/v3/weather/"
           "now.json?key=%s&location=%s&language=zh-Hans&unit=c",
           SENIVERSE_API_KEY, LOCATION);

  ESP_LOGI("WEATHER", "Requesting URL: %s", url);

  esp_http_client_config_t config = {
      .url = url,
      .method = HTTP_METHOD_GET,
      .timeout_ms = 10000,
  };
  esp_http_client_handle_t client = esp_http_client_init(&config);

  esp_err_t err = esp_http_client_open(client, 0);
  if (err == ESP_OK) {
    int status_code = esp_http_client_fetch_headers(client);
    ESP_LOGI("WEATHER", "HTTP Status Code: %d", status_code);

    char local_response_buffer[1024] = {0};
    int read_len = esp_http_client_read(client, local_response_buffer,
                                        sizeof(local_response_buffer) - 1);

    if (read_len > 0) {
      ESP_LOGI("WEATHER", "Raw Response: %s", local_response_buffer);

      cJSON *root = cJSON_Parse(local_response_buffer);
      if (root) {
        cJSON *results = cJSON_GetObjectItem(root, "results");
        if (results && cJSON_IsArray(results) &&
            cJSON_GetArraySize(results) > 0) {
          cJSON *first_result = cJSON_GetArrayItem(results, 0);
          cJSON *location = cJSON_GetObjectItem(first_result, "location");
          cJSON *now = cJSON_GetObjectItem(first_result, "now");

          if (location && now) {
            cJSON *city_name = cJSON_GetObjectItem(location, "name");
            cJSON *weather_text = cJSON_GetObjectItem(now, "text");
            cJSON *temperature = cJSON_GetObjectItem(now, "temperature");
            cJSON *weather_code = cJSON_GetObjectItem(now, "code");

            if (city_name && weather_text && temperature) {
              ESP_LOGI("WEATHER", "City: %s, Weather: %s, Temp: %s C, Code: %s",
                       city_name->valuestring, weather_text->valuestring,
                       temperature->valuestring,
                       weather_code ? weather_code->valuestring : "unknown");
              int code = weather_code ? atoi(weather_code->valuestring) : 0;
              // ??????????????? custom.c ???? LVGL ?????????????? UI
              g_weather_temp = atoi(temperature->valuestring);
              g_weather_code = code;
              strncpy(g_weather_desc, weather_text->valuestring,
                      sizeof(g_weather_desc) - 1);
              g_weather_desc[sizeof(g_weather_desc) - 1] = '\0';
              strncpy(g_weather_city, city_name->valuestring,
                      sizeof(g_weather_city) - 1);
              g_weather_city[sizeof(g_weather_city) - 1] = '\0';
              g_weather_updated = true;
              weather_data_fetched = true;
            } else {
              ESP_LOGE("WEATHER",
                       "Missing required fields in weather response");
            }
          } else {
            ESP_LOGE("WEATHER", "location or now field missing");
          }
        } else {
          ESP_LOGE("WEATHER", "results array is empty or missing");
        }
        cJSON_Delete(root);
      } else {
        ESP_LOGE("WEATHER", "JSON Parse Error");
      }
    } else {
      ESP_LOGE("WEATHER", "Empty response received");
    }
  } else {
    ESP_LOGE("WEATHER", "HTTP GET request failed: %s", esp_err_to_name(err));
  }
  esp_http_client_cleanup(client);

  if (!weather_data_fetched) {
    static bool timer_created = false;
    if (!timer_created) {
      lv_timer_create(weather_retry_timer_cb, 10000, NULL);
      timer_created = true;
      ESP_LOGI("WEATHER", "Created retry timer for weather data");
    }
  }
}