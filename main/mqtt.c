#include "mqtt.h"
#include "cJSON.h"
#include "custom.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include <stdio.h>
#include <string.h>

static const char *TAG = "TB_MQTT";
static esp_mqtt_client_handle_t mqtt_client = NULL;
static bool mqtt_connected = false;

extern int ac_temperature;
extern int ac_mode;
extern int ac_speed;
extern bool ac_power;

extern bool light_kitchen;
extern bool light_livingroom;
extern bool light_study;
extern bool light_toilet;
extern int light_mode;

extern bool fan_power;
extern int fan_speed;
extern int fan_mode;

extern int curtain_position;

static void tb_publish(const char *topic, const char *payload) {
  if (!mqtt_connected || mqtt_client == NULL) {
    ESP_LOGW(TAG, "MQTT not connected, cannot publish");
    return;
  }
  int msg_id = esp_mqtt_client_publish(mqtt_client, topic, payload, 0, 1, 0);
  ESP_LOGI(TAG, "Published to %s, msg_id=%d", topic, msg_id);
}

static void process_rpc_request(const char *topic, const char *data,
                                int data_len) {
  ESP_LOGI(TAG, "RPC request received: %s", topic);

  char request_id[32] = {0};
  const char *id_start = strrchr(topic, '/');
  if (id_start) {
    strncpy(request_id, id_start + 1, sizeof(request_id) - 1);
  }

  cJSON *root = cJSON_Parse(data);
  if (!root) {
    ESP_LOGE(TAG, "Failed to parse RPC JSON");
    return;
  }

  cJSON *method = cJSON_GetObjectItem(root, "method");
  cJSON *params = cJSON_GetObjectItem(root, "params");

  bool success = false;

  cJSON *response = cJSON_CreateObject();

  if (method && cJSON_IsString(method)) {
    ESP_LOGI(TAG, "RPC method: %s", method->valuestring);

    // ========== ??????? ==========
    if (strcmp(method->valuestring, "setAcPower") == 0 && params &&
        cJSON_IsBool(params)) {
      ac_power = cJSON_IsTrue(params);
      ui_update_ac_power(ac_power);
      success = true;
    } else if (strcmp(method->valuestring, "setAcTemperature") == 0 && params &&
               cJSON_IsNumber(params)) {
      int temp = params->valueint;
      if (temp >= 16 && temp <= 30) {
        ac_temperature = temp;
        ui_update_ac_temperature(ac_temperature);
        success = true;
      }
    } else if (strcmp(method->valuestring, "setAcMode") == 0 && params &&
               cJSON_IsNumber(params)) {
      int mode = params->valueint;
      if (mode >= 0 && mode < 4) {
        ac_mode = mode;
        ui_update_ac_mode(ac_mode);
        success = true;
      }
    } else if (strcmp(method->valuestring, "toggleAcMode") == 0) {
      if (ac_power) {
        ac_mode = (ac_mode + 1) % 4;
        ui_update_ac_mode(ac_mode);
      }
      success = true;
    } else if (strcmp(method->valuestring, "setAcSpeed") == 0 && params &&
               cJSON_IsNumber(params)) {
      int speed = params->valueint;
      if (speed >= 0 && speed < 4) {
        ac_speed = speed;
        ui_update_ac_speed(ac_speed);
        success = true;
      }
    } else if (strcmp(method->valuestring, "toggleAcSpeed") == 0) {
      if (ac_power) {
        ac_speed = (ac_speed + 1) % 4;
        ui_update_ac_speed(ac_speed);
      }
      success = true;
    }

    // ========== ?????? ==========
    else if (strcmp(method->valuestring, "setKitchenLight") == 0 && params &&
             cJSON_IsBool(params)) {
      light_kitchen = cJSON_IsTrue(params);
      ui_update_light_kitchen(light_kitchen);
      success = true;
    } else if (strcmp(method->valuestring, "setLivingroomLight") == 0 &&
               params && cJSON_IsBool(params)) {
      light_livingroom = cJSON_IsTrue(params);
      ui_update_light_livingroom(light_livingroom);
      success = true;
    } else if (strcmp(method->valuestring, "setStudyLight") == 0 && params &&
               cJSON_IsBool(params)) {
      light_study = cJSON_IsTrue(params);
      ui_update_light_study(light_study);
      success = true;
    } else if (strcmp(method->valuestring, "setToiletLight") == 0 && params &&
               cJSON_IsBool(params)) {
      light_toilet = cJSON_IsTrue(params);
      ui_update_light_toilet(light_toilet);
      success = true;
    } else if (strcmp(method->valuestring, "setLightMode") == 0 && params &&
               cJSON_IsNumber(params)) {
      int mode = params->valueint;
      if (mode >= 0 && mode < 3) {
        light_mode = mode;
        ui_update_light_mode(light_mode);
        success = true;
      }
    } else if (strcmp(method->valuestring, "toggleLightMode") == 0) {
      light_mode = (light_mode + 1) % 3;
      ui_update_light_mode(light_mode);
      success = true;
    }

    // ========== ??????? ==========
    else if (strcmp(method->valuestring, "setFanPower") == 0 && params &&
             cJSON_IsBool(params)) {
      fan_power = cJSON_IsTrue(params);
      ui_update_fan_power(fan_power);
      success = true;
    } else if (strcmp(method->valuestring, "setFanSpeed") == 0 && params &&
               cJSON_IsNumber(params)) {
      int speed = params->valueint;
      if (speed >= 0 && speed < 3) {
        fan_speed = speed;
        ui_update_fan_speed(fan_speed);
        success = true;
      }
    } else if (strcmp(method->valuestring, "toggleFanSpeed") == 0) {
      if (fan_power) {
        fan_speed = (fan_speed + 1) % 3;
        ui_update_fan_speed(fan_speed);
      }
      success = true;
    } else if (strcmp(method->valuestring, "setFanMode") == 0 && params &&
               cJSON_IsNumber(params)) {
      int mode = params->valueint;
      if (mode >= 0 && mode < 3) {
        fan_mode = mode;
        ui_update_fan_mode(fan_mode);
        success = true;
      }
    } else if (strcmp(method->valuestring, "toggleFanMode") == 0) {
      if (fan_power) {
        fan_mode = (fan_mode + 1) % 3;
        ui_update_fan_mode(fan_mode);
      }
      success = true;
    }

    // ========== ???????? ==========
    else if (strcmp(method->valuestring, "setCurtainPosition") == 0 && params &&
             cJSON_IsNumber(params)) {
      int pos = params->valueint;
      if (pos >= 0 && pos <= 100) {
        curtain_position = pos;
        ui_update_curtain_position(curtain_position);
        success = true;
      }
    }
  }

  char response_topic[128];
  snprintf(response_topic, sizeof(response_topic), "%s%s",
           TB_TOPIC_RPC_RESPONSE, request_id);

  cJSON_AddBoolToObject(response, "success", success);
  char *response_str = cJSON_Print(response);

  tb_publish(response_topic, response_str);

  cJSON_Delete(response);
  free(response_str);
  cJSON_Delete(root);

  mqtt_report_telemetry();
}

static void mqtt_event_handler(void *handler_args, esp_event_base_t base,
                               int32_t event_id, void *event_data) {
  esp_mqtt_event_handle_t event = event_data;
  switch ((esp_mqtt_event_id_t)event_id) {
  case MQTT_EVENT_CONNECTED:
    ESP_LOGI(TAG, "ThingsBoard connected!");
    mqtt_connected = true;

    esp_mqtt_client_subscribe(mqtt_client, TB_TOPIC_RPC_REQUEST, 1);
    ESP_LOGI(TAG, "Subscribed to RPC requests");

    mqtt_report_all_status();
    break;

  case MQTT_EVENT_DISCONNECTED:
    ESP_LOGW(TAG, "ThingsBoard disconnected");
    mqtt_connected = false;
    break;

  case MQTT_EVENT_DATA:
    ESP_LOGI(TAG, "Received message on: %.*s", event->topic_len, event->topic);

    if (strstr(event->topic, "rpc/request") != NULL) {
      process_rpc_request(event->topic, event->data, event->data_len);
    }
    break;

  case MQTT_EVENT_ERROR:
    ESP_LOGE(TAG, "MQTT error occurred");
    if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT) {
      ESP_LOGE(TAG, "Transport error: %s",
               strerror(event->error_handle->esp_transport_sock_errno));
    }
    break;

  default:
    break;
  }
}

void mqtt_app_start(void) {
  esp_mqtt_client_config_t mqtt_cfg = {
      .broker.address.uri = TB_MQTT_URI,
      .credentials.username = TB_ACCESS_TOKEN,
  };

  mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
  esp_mqtt_client_register_event(mqtt_client, ESP_EVENT_ANY_ID,
                                 mqtt_event_handler, NULL);
  esp_mqtt_client_start(mqtt_client);

  ESP_LOGI(TAG, "Connecting to ThingsBoard...");
}

bool mqtt_is_connected(void) { return mqtt_connected; }

void mqtt_report_attributes(void) {
  if (!mqtt_connected)
    return;

  cJSON *root = cJSON_CreateObject();

  cJSON_AddStringToObject(root, "model", "Smart-Pet-Monitor");
  cJSON_AddStringToObject(root, "firmware", "1.0.0");
  cJSON_AddStringToObject(root, "acModeNames", "Cool,Heat,Fan,Dry");
  cJSON_AddStringToObject(root, "acSpeedNames", "Low,Medium,High,Auto");
  cJSON_AddStringToObject(root, "lightModeNames", "Normal,Soft,Bright");
  cJSON_AddStringToObject(root, "fanSpeedNames", "Low,Medium,High");
  cJSON_AddStringToObject(root, "fanModeNames", "Normal,Sleep,Natural");

  char *payload = cJSON_Print(root);
  tb_publish(TB_TOPIC_ATTRIBUTES, payload);

  cJSON_Delete(root);
  free(payload);
}

void mqtt_report_telemetry(void) {
  if (!mqtt_connected)
    return;

  cJSON *root = cJSON_CreateObject();

  cJSON_AddBoolToObject(root, "acPower", ac_power);
  cJSON_AddNumberToObject(root, "acTemperature", ac_temperature);
  cJSON_AddNumberToObject(root, "acMode", ac_mode);
  cJSON_AddNumberToObject(root, "acSpeed", ac_speed);

  cJSON_AddBoolToObject(root, "lightKitchen", light_kitchen);
  cJSON_AddBoolToObject(root, "lightLivingroom", light_livingroom);
  cJSON_AddBoolToObject(root, "lightStudy", light_study);
  cJSON_AddBoolToObject(root, "lightToilet", light_toilet);
  cJSON_AddNumberToObject(root, "lightMode", light_mode);

  cJSON_AddBoolToObject(root, "fanPower", fan_power);
  cJSON_AddNumberToObject(root, "fanSpeed", fan_speed);
  cJSON_AddNumberToObject(root, "fanMode", fan_mode);

  cJSON_AddNumberToObject(root, "curtainPosition", curtain_position);

  char *payload = cJSON_Print(root);
  tb_publish(TB_TOPIC_TELEMETRY, payload);
  tb_publish(TB_TOPIC_ATTRIBUTES, payload);

  cJSON_Delete(root);
  free(payload);

  ESP_LOGI(TAG, "Telemetry & Attributes reported");
}

void mqtt_report_ac_status(void) { mqtt_report_telemetry(); }

void mqtt_report_light_status(void) { mqtt_report_telemetry(); }

void mqtt_report_fan_status(void) { mqtt_report_telemetry(); }

void mqtt_report_curtain_status(void) { mqtt_report_telemetry(); }

void mqtt_report_all_status(void) {
  mqtt_report_attributes();
  mqtt_report_telemetry();
}
