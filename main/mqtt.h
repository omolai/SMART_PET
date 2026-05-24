#ifndef _MQTT_H_
#define _MQTT_H_

#include "esp_err.h"
#include <stdbool.h>

// ThingsBoard MQTT Configuration
#define TB_MQTT_URI "mqtt://thingsboard.cloud:1883"  // ThingsBoard Server Address
#define TB_ACCESS_TOKEN "SSWqdjxPoLBlhCyDqWHG"        // Device Access Token

// ThingsBoard Topics
#define TB_TOPIC_ATTRIBUTES "v1/devices/me/attributes"    // Attributes Topic
#define TB_TOPIC_TELEMETRY "v1/devices/me/telemetry"      // Telemetry Topic
#define TB_TOPIC_RPC_REQUEST "v1/devices/me/rpc/request/+" // RPC Request Topic
#define TB_TOPIC_RPC_RESPONSE "v1/devices/me/rpc/response/" // RPC Response Prefix

/**
 * @brief Initialize MQTT client and connect to ThingsBoard
 */
void mqtt_app_start(void);

/**
 * @brief Get MQTT connection status
 * @return true if connected, false otherwise
 */
bool mqtt_is_connected(void);

/**
 * @brief Report air conditioner status
 */
void mqtt_report_ac_status(void);

/**
 * @brief Report light status
 */
void mqtt_report_light_status(void);

/**
 * @brief Report fan status
 */
void mqtt_report_fan_status(void);

/**
 * @brief Report curtain status
 */
void mqtt_report_curtain_status(void);

/**
 * @brief Report all device status (attributes and telemetry)
 */
void mqtt_report_all_status(void);

/**
 * @brief Report device telemetry data
 */
void mqtt_report_telemetry(void);

/**
 * @brief Report device attributes
 */
void mqtt_report_attributes(void);

#endif
