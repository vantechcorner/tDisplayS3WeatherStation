# Trạm thời tiết Internet ESP32

[English](README.md) · **Tiếng Việt**

Giao diện trạm thời tiết đen trắng cho các board ESP32 gắn LCD nhỏ. Dựa trên bản T-Display S3 gốc của Volos Projects, được **Van Tech Corner** mở rộng thêm phần cứng.

| Board | Thư mục | Độ phân giải | MCU |
|-------|---------|--------------|-----|
| **TTGO T-Display 1.14"** (Classic) | `WeatherTDisplay/` | 240×135 | ESP32 |
| **Waveshare ESP32-Touch-LCD-3.5"** | `WeatherWaveshare35/` | 480×320 | ESP32 |
| **Waveshare ESP32-S3-Touch-LCD-1.54"** | `WeatherWaveshare154/` | 240×240 | ESP32-S3 |
| **T-Display S3 1.9"** | `WeatherTDisplayS3/` | 320×170 | ESP32-S3 |

## Phần cứng

- [LilyGO TTGO T-Display 1.14"](https://lilygo.cc/products/lilygo%C2%AE-ttgo-t-display-1-14-inch-lcd-esp32-control-board) — ESP32 Classic
- [LilyGO T-Display S3 1.9"](https://www.lilygo.cc/0cAg0r) — ESP32-S3
- [Waveshare ESP32-Touch-LCD-3.5"](https://docs.waveshare.com/ESP32-Touch-LCD-3.5) — ESP32 Classic, ST7796 480×320
- [Waveshare ESP32-S3-Touch-LCD-1.54"](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54) — ESP32-S3, ST7789 240×240

## Trước khi nạp firmware

Bạn cần API key miễn phí của [OpenWeatherMap](https://openweathermap.org/api):

1. Đăng ký tại [openweathermap.org/api](https://openweathermap.org/api)
2. Sao chép API key từ trang dashboard
3. Key mới có thể mất tới **2 giờ** để kích hoạt

Nhập key qua cổng cài đặt WiFi (khuyến nghị) hoặc ghi trực tiếp trong code.

---

## Thử nhanh — firmware đã build sẵn (nạp qua web)

Các file nhị phân nằm trong `firmware/` để bạn nạp mà không cần cài PlatformIO hay Arduino IDE.

### Tải firmware

| Board | Thư mục firmware | Dung lượng flash |
|-------|------------------|------------------|
| TTGO T-Display 1.14" | [`firmware/ttgo-t-display-1.14-inch/`](firmware/ttgo-t-display-1.14-inch/) | **4 MB** |
| Waveshare ESP32-Touch-LCD-3.5 | [`firmware/waveshare-35/`](firmware/waveshare-35/) | **16 MB** |
| Waveshare ESP32-S3-Touch-LCD-1.54 | [`firmware/waveshare-esp32-s3-touch-lcd-1.54-inch/`](firmware/waveshare-esp32-s3-touch-lcd-1.54-inch/) | **16 MB** |

### Các file

| File | Offset nạp | Ghi chú |
|------|------------|---------|
| `firmware_full_0x0.bin` | **`0x0`** | **Ảnh gộp (khuyến nghị)** — chỉ một file |
| `bootloader.bin` | `0x1000` (ESP32) / `0x0` (ESP32-S3) | Nạp tách file |
| `partitions.bin` | `0x8000` | Nạp tách file |
| `boot_app0.bin` | `0xE000` | Nạp tách file |
| `firmware.bin` | `0x10000` | Nạp tách file |

> TTGO 1.14" hiện chỉ có các file tách. Thư mục Waveshare có thêm `firmware_full_0x0.bin`.

### Công cụ nạp web (Chrome hoặc Edge)

- [ESP Tool (Spacehuhn)](https://esptool.spacehuhn.com/)
- [Espressif esptool-js](https://espressif.github.io/esptool-js/)

**Ảnh gộp (cách dễ nhất):**

1. Cắm board bằng **cáp USB dữ liệu**.
2. Mở công cụ nạp web → **Connect** → chọn cổng COM.
3. Đặt **Flash size**: **16 MB** (Waveshare) hoặc **4 MB** (TTGO).
4. Thêm **`firmware_full_0x0.bin`** tại offset **`0x0`**.
5. Nạp → đợi xong → Reset / tắt mở nguồn lại.

**File tách:** thêm 4 file `.bin` riêng theo offset ở bảng trên.

**Nếu không thấy cổng COM:** giữ **BOOT**, cắm USB, thả BOOT, rồi Connect lại.

### Sau khi nạp

Lần khởi động đầu (hoặc khi chưa cấu hình WiFi):

1. Kết nối WiFi mở **`VolosWifiConf`** (không mật khẩu).
2. Mở trang cổng cài đặt (captive portal).
3. Nhập WiFi nhà + **OpenWeather API Key**.
4. Lưu — thông tin được giữ trong NVS.

Mở lại cổng cài đặt sau này bằng cách giữ **BOOT** khoảng 3 giây (nếu board hỗ trợ).

### Build gói firmware (dành cho người bảo trì)

```bash
# Waveshare 3.5"
pio run -c platformio-waveshare.ini -e waveshare-35

# Waveshare ESP32-S3 1.54"
pio run -c platformio-waveshare-154.ini -e waveshare-154

# TTGO 1.14"
pio run -e ttgo-t-display
```

Gộp thành một file nạp được (ví dụ ESP32-S3 1.54"):

```bash
python %USERPROFILE%\.platformio\packages\tool-esptoolpy\esptool.py --chip esp32s3 merge_bin ^
  -o firmware/waveshare-esp32-s3-touch-lcd-1.54-inch/firmware_full_0x0.bin ^
  --flash_mode dio --flash_freq 80m --flash_size 16MB ^
  0x0 .pio/build/waveshare-154/bootloader.bin ^
  0x8000 .pio/build/waveshare-154/partitions.bin ^
  0xe000 %USERPROFILE%\.platformio\packages\framework-arduinoespressif32\tools\partitions\boot_app0.bin ^
  0x10000 .pio/build/waveshare-154/firmware.bin
```

Với Waveshare 3.5" (ESP32 classic), dùng `--chip esp32`, `--flash_freq 40m`, và bootloader tại **`0x1000`**.

---

## TTGO T-Display 1.14" (ESP32 Classic)

Giao diện gọn cho màn 240×135. Truy vấn thời tiết dùng vĩ độ/kinh độ.

### PlatformIO

```bash
pio run -e ttgo-t-display -t upload
```

Chân TFT_eSPI lấy từ `User_Setup_TTGO_T_Display.h`.

### Arduino IDE

1. Board: **ESP32 Dev Module** — PSRAM **Disabled**, Flash **4MB**
2. Thư viện: WiFiManager 2.0.17, TFT_eSPI 2.5.x, ArduinoJson 7.1.0, ESP32Time 2.0.6
3. TFT_eSPI: `User_Setups/Setup25_TTGO_T_Display.h`, hoặc copy `WeatherTDisplay/User_Setup_TTGO_T_Display.h` → `TFT_eSPI/User_Setup.h`
4. Mở `WeatherTDisplay/WeatherTDisplay.ino`
5. Chỉnh múi giờ / tọa độ / đơn vị
6. Upload (giữ **BOOT** nếu cần)

### Cấu hình

```cpp
int zone = 7;                    // lệch UTC (ví dụ 7 cho Việt Nam)
const float cityLat = 16.0544f;
const float cityLon = 108.2022f;
String units = "metric";         // metric hoặc imperial
String myAPI = "";               // để trống — dùng cổng cài đặt
```

---

## Waveshare ESP32-Touch-LCD-3.5

Giao diện gốc của tác giả (font tùy chỉnh, biểu đồ 12 giờ) được scale từ 320×170 lên 480×320.

**Quan trọng:** nguồn/reset LCD đi qua **TCA9554** (I2C `0x20`) và đường nguồn qua **AXP2101**. Cả hai được khởi tạo trong `board_init.h` **trước** `tft.init()`. Bỏ bước này → đèn nền sáng nhưng màn hình đen.

### PlatformIO

```bash
pio run -c platformio-waveshare.ini -e waveshare-35 -t upload
```

Board: ESP32 Dev Module, flash 16MB, bật PSRAM. TFT: `User_Setup_Waveshare_ESP32_Touch_LCD_35.h`.

### Arduino IDE

1. Board: **ESP32 Dev Module** — Flash **16MB**, PSRAM **Enabled**
2. Copy `WeatherWaveshare35/User_Setup_Waveshare_ESP32_Touch_LCD_35.h` → `TFT_eSPI/User_Setup.h`
3. Mở `WeatherWaveshare35/WeatherWaveshare35.ino`
4. Chỉnh múi giờ / thành phố / đơn vị; nhập API key qua cổng cài đặt hoặc `myAPI`

---

## Waveshare ESP32-S3-Touch-LCD-1.54

Giao diện vuông **240×240** ST7789 (nhiệt độ, ngày, `hh:mm:ss`, HUM/PRESS/WIND).

**Nút PLUS (GPIO 4)** chuyển thành phố:

| Trang | Thành phố |
|------|-----------|
| 1 | Đà Nẵng (mặc định) |
| 2 | Tam Kỳ |
| 3 | Hồ Chí Minh |

Lựa chọn thành phố được lưu trong NVS.

Chân (TFT_eSPI): MOSI 39, SCLK 38, CS 21, DC 45, RST 40, BL 46 — xem `board_init.h`.

### PlatformIO

```bash
pio run -c platformio-waveshare-154.ini -e waveshare-154 -t upload
```

Board: **ESP32-S3 Dev Module**, Flash **16MB**, PSRAM **OPI**, USB CDC on boot. TFT: `User_Setup_Waveshare_ESP32_S3_Touch_LCD_154.h`.

### Arduino IDE

1. Board: **ESP32S3 Dev Module** — Flash **16MB**, PSRAM **OPI PSRAM**, USB CDC On Boot **Enabled**
2. Copy `WeatherWaveshare154/User_Setup_Waveshare_ESP32_S3_Touch_LCD_154.h` → `TFT_eSPI/User_Setup.h`
3. Mở `WeatherWaveshare154/WeatherWaveshare154.ino`
4. Chỉnh múi giờ / đơn vị; nhập API key qua cổng cài đặt hoặc `myAPI`

---

## T-Display S3 1.9"

Sketch gốc của Volos Projects. Truy vấn thời tiết dùng tên thành phố.

### PlatformIO

```bash
pio run -e t-display-s3 -t upload
```

### Arduino IDE

1. Cấu hình TFT_eSPI cho T-Display S3 (ví dụ LilyGO)
2. Mở `WeatherTDisplayS3/WeatherTDisplayS3.ino`
3. Đặt `town`, `zone`, `units` và **`myAPI`** — bản này không có ô nhập API key trên cổng WiFi

```cpp
int zone = 2;
String town = "Your City";
String myAPI = "";  // bắt buộc
String units = "metric";
```

---

## Xử lý sự cố

| Hiện tượng | Nguyên nhân thường gặp |
|------------|------------------------|
| HTTP **401** | API key sai / chưa kích hoạt — đợi tới 2 giờ sau khi đăng ký |
| HTTP **400** | Tên thành phố sai — ưu tiên lat/lon, hoặc kiểm tra chính tả |
| Màn hình đen (Waveshare 3.5") | Thiếu khởi tạo TCA9554/AXP2101 trước `tft.init()` |
| Upload lỗi | Giữ **BOOT**, kiểm tra cổng COM / cáp USB dữ liệu |

---

## Ghi công

- Thiết kế gốc và firmware S3: **Volos Projects**
- Bản port TTGO T-Display 1.14", Waveshare 3.5" và Waveshare ESP32-S3 1.54": **[Van Tech Corner](https://www.youtube.com/@VanTechCorner)** · [GitHub](https://github.com/vantechcorner)
