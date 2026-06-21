#pragma once

// Mẫu cấu hình. Copy file này thành secrets.h rồi điền thông tin thật.
// secrets.h đã được .gitignore nên sẽ không bị commit.

// ===== CẤU HÌNH WIFI =====
#define WIFI_SSID "your-wifi-ssid"
#define WIFI_PASSWORD "your-wifi-password"

// ===== CẤU HÌNH HIVEMQ =====
#define MQTT_HOST "your-broker.hivemq.cloud"
#define MQTT_PORT 8883
#define MQTT_USER "your-mqtt-user"
#define MQTT_PASSWORD "your-mqtt-password"

// Topic riêng, đặt tên khó đoán để tránh người lạ gửi lệnh bậy.
#define TOPIC_POWER "your-prefix/pc/power_cmd"
#define TOPIC_STATUS "your-prefix/pc/esp_status"
