# ESP32 Internet Weather Station

**English** · [Tiếng Việt](README-VN.md)

Black & white weather station UI for ESP32 boards with a small LCD. Based on the original Volos Projects T-Display S3 build, extended for additional hardware by **Van Tech Corner**.

| Board | Folder | Resolution | MCU |
|-------|--------|------------|-----|
| **TTGO T-Display 1.14"** (Classic) | `WeatherTDisplay/` | 240×135 | ESP32 |
| **Waveshare ESP32-Touch-LCD-3.5"** | `WeatherWaveshare35/` | 480×320 | ESP32 |
| **Waveshare ESP32-S3-Touch-LCD-1.54"** | `WeatherWaveshare154/` | 240×240 | ESP32-S3 |
| **T-Display S3 1.9"** | `WeatherTDisplayS3/` | 320×170 | ESP32-S3 |

## Hardware

- [LilyGO TTGO T-Display 1.14"](https://lilygo.cc/products/lilygo%C2%AE-ttgo-t-display-1-14-inch-lcd-esp32-control-board) — ESP32 Classic
- [LilyGO T-Display S3 1.9"](https://www.lilygo.cc/0cAg0r) — ESP32-S3
- [Waveshare ESP32-Touch-LCD-3.5"](https://docs.waveshare.com/ESP32-Touch-LCD-3.5) — ESP32 Classic, ST7796 480×320
- [Waveshare ESP32-S3-Touch-LCD-1.54"](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54) — ESP32-S3, ST7789 240×240

## Before you flash

You need a free [OpenWeatherMap](https://openweathermap.org/api) API key:

1. Register at [openweathermap.org/api](https://openweathermap.org/api)
2. Copy your API key from the dashboard
3. New keys can take up to **2 hours** to activate

Enter the key via the WiFi setup portal (recommended) or in code.

---

## Quick test — pre-built firmware (Web Flash)

Pre-built binaries are in `firmware/` so you can flash without PlatformIO or Arduino IDE.

### Download

| Board | Firmware folder | Flash size |
|-------|-----------------|------------|
| TTGO T-Display 1.14" | [`firmware/ttgo-t-display-1.14-inch/`](firmware/ttgo-t-display-1.14-inch/) | **4 MB** |
| Waveshare ESP32-Touch-LCD-3.5 | [`firmware/waveshare-35/`](firmware/waveshare-35/) | **16 MB** |
| Waveshare ESP32-S3-Touch-LCD-1.54 | [`firmware/waveshare-esp32-s3-touch-lcd-1.54-inch/`](firmware/waveshare-esp32-s3-touch-lcd-1.54-inch/) | **16 MB** |

### Files

| File | Flash offset | Notes |
|------|----------------|-------|
| `firmware_full_0x0.bin` | **`0x0`** | **Merged image (recommended)** — one file |
| `bootloader.bin` | `0x1000` (ESP32) / `0x0` (ESP32-S3) | Split flash |
| `partitions.bin` | `0x8000` | Split flash |
| `boot_app0.bin` | `0xE000` | Split flash |
| `firmware.bin` | `0x10000` | Split flash |

> TTGO 1.14" currently ships split files only. Waveshare folders include `firmware_full_0x0.bin`.

### Web flasher (Chrome or Edge)

- [ESP Tool (Spacehuhn)](https://esptool.spacehuhn.com/)
- [Espressif esptool-js](https://espressif.github.io/esptool-js/)

**Full image (easiest):**

1. Connect the board with a **USB data cable**.
2. Open a web flasher → **Connect** → select the COM port.
3. Set **Flash size**: **16 MB** (Waveshare) or **4 MB** (TTGO).
4. Add **`firmware_full_0x0.bin`** at offset **`0x0`**.
5. Flash → wait → Reset / power-cycle.

**Split files:** add the four separate `.bin` files with the offsets above.

**If the port does not appear:** hold **BOOT**, plug in USB, release BOOT, then Connect again.

### After flashing

On first boot (or when WiFi is not configured):

1. Connect to the open WiFi **`VolosWifiConf`** (no password).
2. Open the captive portal.
3. Enter home WiFi + **OpenWeather API Key**.
4. Save — settings persist in NVS.

Re-open the portal later by holding **BOOT** ~3 seconds (where supported).

### Building firmware bundles (maintainers)

```bash
# Waveshare 3.5"
pio run -c platformio-waveshare.ini -e waveshare-35

# Waveshare ESP32-S3 1.54"
pio run -c platformio-waveshare-154.ini -e waveshare-154

# TTGO 1.14"
pio run -e ttgo-t-display
```

Merge a single flashable image (example for ESP32-S3 1.54"):

```bash
python %USERPROFILE%\.platformio\packages\tool-esptoolpy\esptool.py --chip esp32s3 merge_bin ^
  -o firmware/waveshare-esp32-s3-touch-lcd-1.54-inch/firmware_full_0x0.bin ^
  --flash_mode dio --flash_freq 80m --flash_size 16MB ^
  0x0 .pio/build/waveshare-154/bootloader.bin ^
  0x8000 .pio/build/waveshare-154/partitions.bin ^
  0xe000 %USERPROFILE%\.platformio\packages\framework-arduinoespressif32\tools\partitions\boot_app0.bin ^
  0x10000 .pio/build/waveshare-154/firmware.bin
```

For Waveshare 3.5" (ESP32 classic), use `--chip esp32`, `--flash_freq 40m`, and bootloader at **`0x1000`**.

---

## TTGO T-Display 1.14" (ESP32 Classic)

Compact UI for 240×135. Weather query uses latitude/longitude.

### PlatformIO

```bash
pio run -e ttgo-t-display -t upload
```

TFT_eSPI pins via `User_Setup_TTGO_T_Display.h`.

### Arduino IDE

1. Board: **ESP32 Dev Module** — PSRAM **Disabled**, Flash **4MB**
2. Libraries: WiFiManager 2.0.17, TFT_eSPI 2.5.x, ArduinoJson 7.1.0, ESP32Time 2.0.6
3. TFT_eSPI: `User_Setups/Setup25_TTGO_T_Display.h`, or copy `WeatherTDisplay/User_Setup_TTGO_T_Display.h` → `TFT_eSPI/User_Setup.h`
4. Open `WeatherTDisplay/WeatherTDisplay.ino`
5. Edit timezone / coordinates / units
6. Upload (hold **BOOT** if needed)

### Configuration

```cpp
int zone = 7;                    // UTC offset (e.g. 7 for Vietnam)
const float cityLat = 16.0544f;
const float cityLon = 108.2022f;
String units = "metric";         // metric or imperial
String myAPI = "";               // leave empty — use setup portal
```

---

## Waveshare ESP32-Touch-LCD-3.5

Original author UI (custom fonts, 12-hour graph) scaled from 320×170 to 480×320.

**Important:** LCD power/reset go through **TCA9554** (I2C `0x20`) and power rails through **AXP2101**. Both are initialized in `board_init.h` **before** `tft.init()`. Skipping this → backlight on, black screen.

### PlatformIO

```bash
pio run -c platformio-waveshare.ini -e waveshare-35 -t upload
```

Board: ESP32 Dev Module, 16MB flash, PSRAM enabled. TFT: `User_Setup_Waveshare_ESP32_Touch_LCD_35.h`.

### Arduino IDE

1. Board: **ESP32 Dev Module** — Flash **16MB**, PSRAM **Enabled**
2. Copy `WeatherWaveshare35/User_Setup_Waveshare_ESP32_Touch_LCD_35.h` → `TFT_eSPI/User_Setup.h`
3. Open `WeatherWaveshare35/WeatherWaveshare35.ino`
4. Edit timezone / city / units; enter API key via portal or `myAPI`

---

## Waveshare ESP32-S3-Touch-LCD-1.54

Square **240×240** ST7789 UI (temperature, date, `hh:mm:ss`, HUM/PRESS/WIND).

**PLUS button (GPIO 4)** cycles cities:

| Page | City |
|------|------|
| 1 | Da Nang (default) |
| 2 | Tam Ky |
| 3 | Ho Chi Minh |

City selection is saved in NVS.

Pins (TFT_eSPI): MOSI 39, SCLK 38, CS 21, DC 45, RST 40, BL 46 — see `board_init.h`.

### PlatformIO

```bash
pio run -c platformio-waveshare-154.ini -e waveshare-154 -t upload
```

Board: **ESP32-S3 Dev Module**, Flash **16MB**, PSRAM **OPI**, USB CDC on boot. TFT: `User_Setup_Waveshare_ESP32_S3_Touch_LCD_154.h`.

### Arduino IDE

1. Board: **ESP32S3 Dev Module** — Flash **16MB**, PSRAM **OPI PSRAM**, USB CDC On Boot **Enabled**
2. Copy `WeatherWaveshare154/User_Setup_Waveshare_ESP32_S3_Touch_LCD_154.h` → `TFT_eSPI/User_Setup.h`
3. Open `WeatherWaveshare154/WeatherWaveshare154.ino`
4. Edit timezone / units; enter API key via portal or `myAPI`

---

## T-Display S3 1.9"

Original Volos Projects sketch. Weather query uses city name.

### PlatformIO

```bash
pio run -e t-display-s3 -t upload
```

### Arduino IDE

1. Configure TFT_eSPI for T-Display S3 (LilyGO examples)
2. Open `WeatherTDisplayS3/WeatherTDisplayS3.ino`
3. Set `town`, `zone`, `units`, and **`myAPI`** — this variant has no WiFi portal field for the API key

```cpp
int zone = 2;
String town = "Your City";
String myAPI = "";  // required
String units = "metric";
```

---

## Troubleshooting

| Symptom | Likely cause |
|---------|----------------|
| HTTP **401** | Invalid / inactive API key — wait up to 2 h after registration |
| HTTP **400** | Bad city name — prefer lat/lon, or check spelling |
| Black screen (Waveshare 3.5") | Missing TCA9554/AXP2101 init before `tft.init()` |
| Upload fails | Hold **BOOT**, check COM port / USB data cable |

---

## Credits

- Original design and S3 firmware: **Volos Projects**
- TTGO T-Display 1.14", Waveshare 3.5", and Waveshare ESP32-S3 1.54" ports: **[Van Tech Corner](https://www.youtube.com/@VanTechCorner)** · [GitHub](https://github.com/vantechcorner)
