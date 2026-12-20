#include <WiFiManager.h>
#include <WiFiClientSecure.h>
#include <TFT_eSPI.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <ESP32Time.h>
#include <Preferences.h>
#include "board_init.h"
#include "NotoSansBold15.h"
#include "tinyFont.h"
#include "smallFont.h"
#include "midleFont.h"
#include "bigFont.h"
#include "font18.h"

TFT_eSPI tft = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&tft);
TFT_eSprite tickerSprite = TFT_eSprite(&tft);
ESP32Time rtc(0);
Preferences prefs;

#define SCREEN_W 240
#define SCREEN_H 240

struct CityPage {
  const char* name;
  float lat;
  float lon;
};

// Page 1 Da Nang · Page 2 Tam Ky · Page 3 Ho Chi Minh
const CityPage cities[] = {
  { "Da Nang", 16.0544f, 108.2022f },
  { "Tam Ky", 15.5667f, 108.4833f },
  { "Ho Chi Minh", 10.8231f, 106.6297f },
};
const int cityCount = sizeof(cities) / sizeof(cities[0]);

//#################### EDIT THIS  ###################
int zone = 7;
String myAPI = "0e57448a17071ff78c5eaefb40312327";
String units = "metric";
//#################### end of edits ###################

int cityIndex = 0;
String town = cities[0].name;
float cityLat = cities[0].lat;
float cityLon = cities[0].lon;

const char* ntpServer = "pool.ntp.org";
String server;

char apiKeyBuffer[48] = "";

int tickerX = 8;
unsigned long timePased = 0;
unsigned long lastDrawMs = 0;
unsigned long lastPlusMs = 0;
int counter = 0;
bool plusWasPressed = false;

#define DRAW_INTERVAL_MS 200
#define PLUS_DEBOUNCE_MS 250

String lastClock = "";
String lastTicker = "";

unsigned short grays[13];

const char* PPlbl[] = { "HUM", "PRESS", "WIND" };
const char* PPlblU[] = { "%", "hPa", "m/s" };

float temperature = 0;
float wData[3] = {0, 0, 0};
String Wmsg = "Loading...";
String description = "";

void initGrays();
void buildServer();
void loadApiKey();
void saveApiKey(const String& key);
void loadCityIndex();
void saveCityIndex();
void applyCity(int index, bool fetchNow);
void handlePlusButton();
void getData();
void draw(bool force = false);

void loadApiKey() {
  prefs.begin("weather", true);
  String stored = prefs.getString("apikey", "");
  prefs.end();
  if (stored.length() > 0) {
    myAPI = stored;
  }
}

void saveApiKey(const String& key) {
  prefs.begin("weather", false);
  prefs.putString("apikey", key);
  prefs.end();
  myAPI = key;
}

void loadCityIndex() {
  prefs.begin("weather", true);
  cityIndex = prefs.getInt("cityIdx", 0);
  prefs.end();
  if (cityIndex < 0 || cityIndex >= cityCount) {
    cityIndex = 0;
  }
}

void saveCityIndex() {
  prefs.begin("weather", false);
  prefs.putInt("cityIdx", cityIndex);
  prefs.end();
}

void buildServer() {
  server = "https://api.openweathermap.org/data/2.5/weather?lat=" + String(cityLat, 4)
         + "&lon=" + String(cityLon, 4)
         + "&appid=" + myAPI + "&units=" + units;
}

void applyCity(int index, bool fetchNow) {
  if (index < 0 || index >= cityCount) {
    index = 0;
  }
  cityIndex = index;
  town = cities[cityIndex].name;
  cityLat = cities[cityIndex].lat;
  cityLon = cities[cityIndex].lon;
  saveCityIndex();
  buildServer();
  description = "";
  Wmsg = "Loading " + town + "...";
  if (fetchNow) {
    getData();
  }
}

void initGrays() {
  const uint8_t levels[] = {250, 220, 190, 160, 130, 100, 75, 55, 40, 28, 18, 12, 8};
  for (int i = 0; i < 13; i++) {
    uint8_t c = levels[i];
    grays[i] = tft.color565(c, c, c);
  }
}

void setTime() {
  configTime(3600 * zone, 0, ntpServer);
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    rtc.setTimeStruct(timeinfo);
  }
}

void handlePlusButton() {
  const bool pressed = digitalRead(WS154_PLUS_BTN) == LOW;
  if (pressed && !plusWasPressed && (millis() - lastPlusMs > PLUS_DEBOUNCE_MS)) {
    lastPlusMs = millis();
    applyCity((cityIndex + 1) % cityCount, true);
    tickerX = 8;
    draw(true);
  }
  plusWasPressed = pressed;
}

void setup() {
  Serial.begin(115200);
  delay(200);

  ws154InitBoard();
  loadCityIndex();
  applyCity(cityIndex, false);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Connecting WiFi...", 30, 110, 2);

  sprite.createSprite(SCREEN_W, SCREEN_H);
  tickerSprite.createSprite(224, 18);

  strncpy(apiKeyBuffer, myAPI.c_str(), sizeof(apiKeyBuffer) - 1);
  apiKeyBuffer[sizeof(apiKeyBuffer) - 1] = '\0';

  WiFiManager wifiManager;
  WiFiManagerParameter customApiKey(
    "apikey", "OpenWeather API Key", apiKeyBuffer, sizeof(apiKeyBuffer) - 1);
  wifiManager.addParameter(&customApiKey);
  wifiManager.setConfigPortalTimeout(180);

  if (!wifiManager.autoConnect("VolosWifiConf")) {
    Serial.println("Failed to connect and hit timeout");
    delay(3000);
    ESP.restart();
  }

  String newKey = customApiKey.getValue();
  if (newKey.length() >= 20) {
    saveApiKey(newKey);
    buildServer();
  }

  saveApiKey("0e57448a17071ff78c5eaefb40312327");
  buildServer();

  Serial.println("Connected.");
  setTime();
  getData();
  initGrays();
  tft.fillScreen(TFT_BLACK);
  draw(true);
}

void getData() {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  if (!http.begin(client, server)) {
    Serial.println("HTTP begin failed");
    Wmsg = "HTTP begin failed";
    return;
  }

  int httpResponseCode = http.GET();
  if (httpResponseCode == HTTP_CODE_OK) {
    StaticJsonDocument<1024> doc;
    DeserializationError error = deserializeJson(doc, http.getString());

    if (!error) {
      temperature = doc["main"]["temp"];
      wData[0] = doc["main"]["humidity"];
      wData[1] = doc["main"]["pressure"];
      wData[2] = doc["wind"]["speed"];

      const char* desc = doc["weather"][0]["description"];
      description = desc ? String(desc) : "";

      Wmsg = town + " · " + description + " · Updated " + rtc.getTime();

      Serial.print(town);
      Serial.print(" Temperature: ");
      Serial.println(temperature);
    } else {
      Serial.print("JSON error: ");
      Serial.println(error.c_str());
      Wmsg = "JSON error";
    }
  } else {
    Serial.print("HTTP ERROR ");
    Serial.println(httpResponseCode);
    Wmsg = "API error " + String(httpResponseCode);
  }

  http.end();
}

void draw(bool force) {
  String clock = rtc.getTime().substring(0, 8);  // hh:mm:ss
  bool clockChanged = clock != lastClock;
  bool tickerChanged = Wmsg != lastTicker;

  if (!force && !clockChanged && !tickerChanged && (millis() - lastDrawMs < DRAW_INTERVAL_MS)) {
    return;
  }

  lastDrawMs = millis();
  lastClock = clock;
  lastTicker = Wmsg;

  sprite.fillSprite(TFT_BLACK);

  // Header: title + full clock hh:mm:ss
  sprite.loadFont(font18);
  sprite.setTextDatum(TL_DATUM);
  sprite.setTextColor(grays[1], TFT_BLACK);
  sprite.drawString("WEATHER", 8, 8);
  sprite.setTextDatum(TR_DATUM);
  sprite.setTextColor(grays[2], TFT_BLACK);
  sprite.drawString(clock, 232, 8);
  sprite.unloadFont();

  // Town (left) + date dd/mm/yyyy (right)
  sprite.loadFont(NotoSansBold15);
  sprite.setTextDatum(TL_DATUM);
  sprite.setTextColor(grays[3], TFT_BLACK);
  sprite.drawString(town, 8, 30);
  sprite.setTextDatum(TR_DATUM);
  sprite.setTextColor(grays[5], TFT_BLACK);
  sprite.drawString(rtc.getTime("%d/%m/%Y"), 232, 30);
  sprite.unloadFont();

  // Page dots under town
  for (int i = 0; i < cityCount; i++) {
    const int cx = 14 + i * 12;
    const int cy = 52;
    if (i == cityIndex) {
      sprite.fillCircle(cx, cy, 3, grays[1]);
    } else {
      sprite.drawCircle(cx, cy, 3, grays[6]);
    }
  }

  sprite.drawFastHLine(8, 60, 224, grays[9]);

  // Big temperature
  sprite.setTextDatum(MC_DATUM);
  sprite.loadFont(bigFont);
  sprite.setTextColor(grays[0], TFT_BLACK);
  sprite.drawFloat(temperature, 1, 110, 100);
  sprite.unloadFont();

  sprite.loadFont(font18);
  sprite.setTextDatum(TL_DATUM);
  sprite.setTextColor(grays[3], TFT_BLACK);
  sprite.drawString(units == "imperial" ? "F" : "C", 175, 78);
  sprite.fillCircle(170, 82, 2, grays[3]);
  sprite.unloadFont();

  if (description.length() > 0) {
    sprite.loadFont(NotoSansBold15);
    sprite.setTextDatum(TC_DATUM);
    sprite.setTextColor(grays[5], TFT_BLACK);
    sprite.drawString(description, 120, 128);
    sprite.unloadFont();
  }

  // HUM / PRESS / WIND
  const int boxW = 70;
  const int boxH = 44;
  const int boxY = 158;
  const int gap = 6;
  const int startX = 8;

  for (int i = 0; i < 3; i++) {
    const int x = startX + i * (boxW + gap);
    sprite.fillSmoothRoundRect(x, boxY, boxW, boxH, 4, grays[9], TFT_BLACK);

    sprite.setTextDatum(TC_DATUM);
    sprite.setTextColor(grays[4], grays[9]);
    sprite.drawString(PPlbl[i], x + boxW / 2, boxY + 6);

    sprite.loadFont(font18);
    sprite.setTextColor(grays[1], grays[9]);
    String value;
    if (i == 0) {
      value = String((int)wData[i]) + PPlblU[i];
    } else if (i == 1) {
      value = String((int)wData[i]);
    } else {
      value = String(wData[i], 1);
    }
    sprite.drawString(value, x + boxW / 2, boxY + 24);
    sprite.unloadFont();
  }

  tickerSprite.fillSprite(grays[10]);
  tickerSprite.setTextDatum(TL_DATUM);
  tickerSprite.setTextColor(grays[2], grays[10]);
  tickerSprite.drawString(Wmsg, tickerX, 3);
  tickerSprite.pushToSprite(&sprite, 8, 214);

  sprite.pushSprite(0, 0);
}

void updateData() {
  tickerX--;
  if (tickerX < -((int)Wmsg.length() * 8)) {
    tickerX = 224;
  }

  if (millis() > timePased + 180000) {
    timePased = millis();
    counter++;
    getData();
    draw(true);

    if (counter >= 10) {
      setTime();
      counter = 0;
      draw(true);
    }
  }
}

void loop() {
  handlePlusButton();
  updateData();
  draw(false);
  delay(5);
}
