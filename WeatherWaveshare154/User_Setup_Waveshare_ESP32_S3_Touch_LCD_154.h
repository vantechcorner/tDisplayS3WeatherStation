// TFT_eSPI setup for Waveshare ESP32-S3-Touch-LCD-1.54
// ST7789 240x240 IPS, 4-wire SPI
// Docs: https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54

#define USER_SETUP_ID 154

#define ST7789_DRIVER

#define TFT_WIDTH 240
#define TFT_HEIGHT 240

#define TFT_MOSI 39
#define TFT_SCLK 38
#define TFT_MISO -1
#define TFT_CS 21
#define TFT_DC 45
#define TFT_RST 40

#define TFT_BL 46
#define TFT_BACKLIGHT_ON HIGH

#define TFT_INVERSION_ON
#define TFT_RGB_ORDER TFT_RGB

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF

#define SMOOTH_FONT

#define SPI_FREQUENCY 40000000
#define SPI_READ_FREQUENCY 6000000
