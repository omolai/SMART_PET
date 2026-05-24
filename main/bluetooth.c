#include "bluetooth.h"
#include "custom.h"
#include "esp_log.h"
#include "host/ble_hs.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

static const char *TAG = "BLE_SERVER";

// 提前声明广播函数，解决相互调用的顺序问题
static void ble_app_advertise(void);

// =================================================================
// 1. 定义蓝牙服务和特征值的 UUID
// =================================================================
static const ble_uuid128_t gatt_svr_svc_uuid =
    BLE_UUID128_INIT(0xf6, 0x6d, 0xc9, 0x07, 0x71, 0x00, 0x16, 0xb0, 0xe1, 0x45,
                     0x7e, 0x89, 0x9e, 0x65, 0x3a, 0x5c);

static const ble_uuid128_t gatt_svr_chr_uuid =
    BLE_UUID128_INIT(0xf7, 0x6d, 0xc9, 0x07, 0x71, 0x00, 0x16, 0xb0, 0xe1, 0x45,
                     0x7e, 0x89, 0x9e, 0x65, 0x3a, 0x5c);

// =================================================================
// 2. 处理手机发来的指令 (回调函数)
// =================================================================
static int gatt_svr_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                               struct ble_gatt_access_ctxt *ctxt, void *arg) {
  if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
    char rx_buf[64] = {0};
    int len = OS_MBUF_PKTLEN(ctxt->om);
    if (len > 0 && len < sizeof(rx_buf)) {
      os_mbuf_copydata(ctxt->om, 0, len, rx_buf);
      ESP_LOGI(TAG, "💌 收到手机发来的指令: %s", rx_buf);
    }
  }
  return 0;
}

// =================================================================
// 3. 注册服务菜单
// =================================================================
static const struct ble_gatt_svc_def gatt_svr_svcs[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &gatt_svr_svc_uuid.u,
        .characteristics =
            (struct ble_gatt_chr_def[]){{
                                            .uuid = &gatt_svr_chr_uuid.u,
                                            .access_cb = gatt_svr_chr_access,
                                            .flags = BLE_GATT_CHR_F_WRITE,
                                        },
                                        {0}},
    },
    {0}};

// =================================================================
// 4. 蓝牙连接事件回调
// =================================================================
static int ble_gap_event(struct ble_gap_event *event, void *arg) {
  switch (event->type) {
  case BLE_GAP_EVENT_CONNECT:
    if (event->connect.status == 0) {
      ESP_LOGI(TAG, "✅ 手机连接成功！");
      // 获取连接设备的MAC地址并显示
      uint8_t addr[6];
      ble_hs_id_copy_addr(BLE_ADDR_PUBLIC, addr, NULL);
      char mac_str[18];
      snprintf(mac_str, sizeof(mac_str), "%02x:%02x:%02x:%02x:%02x:%02x",
               addr[0], addr[1], addr[2], addr[3], addr[4], addr[5]);
      ui_update_ble_status(true, mac_str);
    } else {
      ble_app_advertise(); // 连接失败，重新广播
    }
    break;
  case BLE_GAP_EVENT_DISCONNECT:
    ESP_LOGI(TAG, "❌ 手机断开连接");
    ui_update_ble_status(false, NULL);
    ble_app_advertise(); // 断开后重新广播
    break;
  }
  return 0;
}

// =================================================================
// 5. 开启蓝牙广播
// =================================================================
static void ble_app_advertise(void) {
  struct ble_gap_adv_params adv_params;
  struct ble_hs_adv_fields fields;
  const char *name;

  memset(&fields, 0, sizeof fields);

  fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
  name = ble_svc_gap_device_name();
  fields.name = (uint8_t *)name;
  fields.name_len = strlen(name);
  fields.name_is_complete = 1;

  // 【已修复】这里使用的是正确的 API：ble_gap_adv_set_fields
  ble_gap_adv_set_fields(&fields);

  // 自动推断本机地址类型
  uint8_t own_addr_type;
  ble_hs_id_infer_auto(0, &own_addr_type);

  memset(&adv_params, 0, sizeof adv_params);
  adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
  adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;

  // 【已修复】把 ble_gap_event 回调函数正式挂载进来
  ble_gap_adv_start(own_addr_type, NULL, BLE_HS_FOREVER, &adv_params,
                    ble_gap_event, NULL);

  ESP_LOGI(TAG, "📡 蓝牙广播已开启，等待手机连接...");
}

static void ble_on_sync(void) {
  ble_svc_gap_device_name_set("SMART_PET");
  ble_app_advertise();
}

static void ble_host_task(void *param) {
  ESP_LOGI(TAG, "BLE Host Task Started");
  nimble_port_run();
  nimble_port_freertos_deinit();
}

void ble_app_init(void) {
  ESP_LOGI(TAG, "Initializing NimBLE Server...");
  ESP_ERROR_CHECK(nimble_port_init());

  ble_gatts_count_cfg(gatt_svr_svcs);
  ble_gatts_add_svcs(gatt_svr_svcs);

  ble_hs_cfg.sync_cb = ble_on_sync;

  nimble_port_freertos_init(ble_host_task);
}