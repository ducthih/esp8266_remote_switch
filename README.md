# ESP8266 Remote Switch — Bật PC từ xa qua MQTT

Dùng module ESP8266 (NodeMCU) để **bật PC từ xa**: ESP nhận lệnh qua MQTT (HiveMQ Cloud, TLS) rồi kích một transistor giả lập nhấn nút nguồn trên mainboard.

## Phần cứng

- NodeMCU ESP8266
- Transistor (hoặc opto/relay) nối song song với 2 chân nút nguồn của mainboard
- Chân điều khiển: **GPIO5 (D1)** — `RELAY_PIN` trong code

## Thư viện cần cài (Arduino IDE / Library Manager)

- `PubSubClient` (Nick O'Leary)
- ESP8266 core (board `NodeMCU 1.0`) — đã có sẵn `ESP8266WiFi`, `WiFiClientSecure`

## Cấu hình

1. Copy `secrets.example.h` thành `secrets.h`.
2. Điền thông tin thật vào `secrets.h`:
   - `WIFI_SSID`, `WIFI_PASSWORD`
   - `MQTT_HOST` / `MQTT_PORT` / `MQTT_USER` / `MQTT_PASSWORD` (HiveMQ Cloud)
   - `TOPIC_POWER`, `TOPIC_STATUS` — đặt tên khó đoán

> `secrets.h` đã được `.gitignore`, không bị commit. Khi chia sẻ chỉ commit `secrets.example.h`.

## Cách hoạt động

1. ESP kết nối WiFi → kết nối MQTT broker (TLS) → subscribe `TOPIC_POWER`.
2. Gửi `ON` hoặc `PRESS` vào `TOPIC_POWER` → ESP kích nút nguồn (HIGH 300ms).

### MQTT topics

| Topic          | Hướng   | Nội dung                                              |
|----------------|---------|------------------------------------------------------|
| `TOPIC_POWER`  | nhận    | `ON` / `PRESS` để nhấn nút nguồn                      |
| `TOPIC_STATUS` | gửi     | `ESP8266 online`, `Da kich nut nguon` |

## Lưu ý

- **Bảo mật TLS**: code dùng `setInsecure()` (bỏ qua xác thực certificate) cho đơn giản, chấp nhận rủi ro MITM trong mạng nhà tin cậy. Production nên nhúng CA cert + đồng bộ NTP.
- Lệnh `ON` **không** gửi kèm cờ retain; ESP cũng tự xóa retained cũ khi reconnect để tránh vô tình nhấn nút nguồn lại sau mỗi lần kết nối lại.

## License

MIT — xem [LICENSE](LICENSE).
