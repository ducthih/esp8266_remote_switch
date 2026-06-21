#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

// Thông tin nhạy cảm (WiFi/MQTT credential, topic) nằm trong secrets.h (đã .gitignore).
// Copy secrets.example.h thành secrets.h và điền thông tin thật trước khi build.
#include "secrets.h"

// ===== CHÂN GPIO ĐIỀU KHIỂN TRANSISTOR =====
const int RELAY_PIN = 5; // D1 trên NodeMCU = GPIO5

WiFiClientSecure espClient;
PubSubClient client(espClient);

unsigned long lastReconnectAttempt = 0;

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Đang kết nối WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true); // tự kết nối lại khi rớt WiFi sau này
  WiFi.persistent(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // Có timeout để không kẹt mãi trong setup nếu WiFi chưa sẵn sàng lúc khởi động;
  // loop() sẽ tiếp tục chờ WiFi tự kết nối lại.
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > 60000) {
      Serial.println("");
      Serial.println("Hết thời gian chờ WiFi, sẽ thử lại trong loop");
      return;
    }
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi đã kết nối");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// Hàm giả lập nhấn nút nguồn: kích chân GPIO lên HIGH trong khoảng thời gian ngắn
void pressPowerButton() {
  Serial.println(">> Đang kích nút nguồn...");
  digitalWrite(RELAY_PIN, HIGH);
  delay(300); // 300ms đủ để mainboard nhận diện, có thể chỉnh 200-500ms
  digitalWrite(RELAY_PIN, LOW);
  Serial.println(">> Đã nhả nút nguồn");
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.print("Nhận lệnh trên topic [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  if (String(topic) == TOPIC_POWER) {
    if (message == "ON" || message == "PRESS") {
      pressPowerButton();
      client.publish(TOPIC_STATUS, "Da kich nut nguon");
    }
  }
}

boolean reconnect() {
  Serial.print("Đang kết nối MQTT...");
  // clientId nên unique để tránh trùng nếu có nhiều thiết bị
  String clientId = "ESP8266PCPower-" + String(ESP.getChipId());

  if (client.connect(clientId.c_str(), MQTT_USER, MQTT_PASSWORD)) {
    Serial.println("Đã kết nối MQTT broker");
    // Xóa retained message cũ trên topic lệnh TRƯỚC khi subscribe,
    // tránh việc một lệnh "ON" giữ lại (retained) bị phát lại mỗi lần reconnect
    // và vô tình nhấn nút nguồn ngoài ý muốn.
    client.publish(TOPIC_POWER, "", true);
    client.subscribe(TOPIC_POWER);
    client.publish(TOPIC_STATUS, "ESP8266 online");
  } else {
    Serial.print("Lỗi kết nối, rc=");
    Serial.println(client.state());
  }
  return client.connected();
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // đảm bảo ban đầu không kích

  setup_wifi();

  // CHẤP NHẬN RỦI RO: bỏ qua xác thực certificate (không chống được MITM).
  // OK cho mạng nhà tin cậy. Production nên nhúng CA cert + đồng bộ NTP rồi
  // dùng setTrustAnchors() thay cho setInsecure().
  espClient.setInsecure();

  client.setServer(MQTT_HOST, MQTT_PORT);
  client.setCallback(callback);

  lastReconnectAttempt = 0;
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    return; // chờ WiFi tự kết nối lại, chưa cần xử lý MQTT
  }
  if (!client.connected()) {
    unsigned long now = millis();
    if (now - lastReconnectAttempt > 5000) {
      lastReconnectAttempt = now;
      if (reconnect()) {
        lastReconnectAttempt = 0;
      }
    }
  } else {
    client.loop();
  }
}
