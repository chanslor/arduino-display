/*
 * USGS River Monitor - 6 River Display
 * For ELEGOO UNO R3 with 2.8" TFT Touch Screen (320x240)
 *
 * Displays real-time data for 6 river gauges:
 * - Locust Fork, Town Creek, South Sauty
 * - Tellico River, Little River Canyon, Short Creek
 *
 * Features:
 * - Color-coded flow status (red=high, green=normal, blue=low)
 * - Trend arrows (up/down/steady)
 * - Temperature and wind data
 * - 3-day rainfall forecast
 * - Auto-refresh every 60 seconds
 */

#include <Adafruit_GFX.h>
#include <Adafruit_TFTLCD.h>
#include <WiFiNINA.h>
#include <ArduinoJson.h>

// TFT pin configuration for ELEGOO UNO R3
#define LCD_CS A3
#define LCD_CD A2
#define LCD_WR A1
#define LCD_RD A0
#define LCD_RESET A4

// Color definitions
#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF
#define ORANGE  0xFD20
#define DARKGREEN 0x03E0
#define GRAY    0x8410

// Initialize TFT
Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);

// WiFi credentials - CHANGE THESE!
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// API configuration
const char* server = "docker-blue-sound-1751.fly.dev";
const int port = 443; // HTTPS

// River site IDs
const char* rivers[6] = {
  "02455000",  // Locust Fork
  "03572900",  // Town Creek
  "03572690",  // South Sauty
  "03518500",  // Tellico River
  "02399200",  // Little River Canyon
  "1"          // Short Creek
};

// River data structure
struct RiverData {
  char name[25];
  float cfs;
  char trend[10];
  float temp_f;
  float wind_mph;
  float qpf_today;
  float qpf_day3;
  bool in_range;
  unsigned long last_update;
};

RiverData riverData[6];
WiFiSSLClient client;
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 60000; // 60 seconds

void setup() {
  Serial.begin(9600);
  Serial.println(F("USGS River Monitor Starting..."));

  // Initialize TFT
  tft.reset();
  uint16_t identifier = tft.readID();
  tft.begin(identifier);
  tft.setRotation(1); // Landscape mode

  // Draw initial screen
  drawSplashScreen();
  delay(2000);

  // Connect to WiFi
  connectWiFi();

  // Initial data fetch
  fetchAllRivers();

  // Draw main display
  drawMainScreen();
}

void loop() {
  unsigned long currentMillis = millis();

  // Update every 60 seconds
  if (currentMillis - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = currentMillis;
    fetchAllRivers();
    drawMainScreen();
  }

  delay(100);
}

void drawSplashScreen() {
  tft.fillScreen(BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(40, 80);
  tft.println(F("USGS River"));
  tft.setCursor(60, 115);
  tft.println(F("Monitor"));
  tft.setTextSize(1);
  tft.setCursor(90, 160);
  tft.println(F("6 River Display"));
}

void connectWiFi() {
  tft.fillScreen(BLACK);
  tft.setTextColor(CYAN);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println(F("Connecting WiFi..."));

  Serial.print(F("Connecting to "));
  Serial.println(ssid);

  int attempts = 0;
  while (WiFi.begin(ssid, password) != WL_CONNECTED && attempts < 10) {
    delay(1000);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    tft.setTextColor(GREEN);
    tft.setCursor(10, 40);
    tft.println(F("Connected!"));
    Serial.println(F("\nWiFi Connected"));
    Serial.print(F("IP: "));
    Serial.println(WiFi.localIP());
    delay(1000);
  } else {
    tft.setTextColor(RED);
    tft.setCursor(10, 40);
    tft.println(F("Failed!"));
    Serial.println(F("\nWiFi Failed"));
  }
}

void fetchAllRivers() {
  Serial.println(F("\n=== Fetching River Data ==="));

  for (int i = 0; i < 6; i++) {
    fetchRiverData(i);
    delay(500); // Brief delay between requests
  }

  Serial.println(F("=== Update Complete ===\n"));
}

void fetchRiverData(int riverIndex) {
  Serial.print(F("Fetching river "));
  Serial.print(riverIndex);
  Serial.print(F(" ("));
  Serial.print(rivers[riverIndex]);
  Serial.println(F(")"));

  if (!client.connect(server, port)) {
    Serial.println(F("Connection failed"));
    return;
  }

  // Build API request
  String url = "/api/river-levels/";
  url += rivers[riverIndex];

  client.print(F("GET "));
  client.print(url);
  client.println(F(" HTTP/1.1"));
  client.print(F("Host: "));
  client.println(server);
  client.println(F("Connection: close"));
  client.println();

  // Wait for response
  unsigned long timeout = millis();
  while (client.available() == 0) {
    if (millis() - timeout > 5000) {
      Serial.println(F("Timeout"));
      client.stop();
      return;
    }
  }

  // Skip HTTP headers
  bool headersEnded = false;
  while (client.available() && !headersEnded) {
    String line = client.readStringUntil('\n');
    if (line == "\r") {
      headersEnded = true;
    }
  }

  // Parse JSON response
  StaticJsonDocument<1024> doc;
  DeserializationError error = deserializeJson(doc, client);

  client.stop();

  if (error) {
    Serial.print(F("JSON parse failed: "));
    Serial.println(error.c_str());
    return;
  }

  // Extract data
  strlcpy(riverData[riverIndex].name, doc["name"] | "Unknown", sizeof(riverData[riverIndex].name));

  const char* flowStr = doc["flow"];
  if (flowStr) {
    riverData[riverIndex].cfs = atof(flowStr);
  }

  const char* trendStr = doc["trend"];
  if (trendStr) {
    strlcpy(riverData[riverIndex].trend, trendStr, sizeof(riverData[riverIndex].trend));
  }

  riverData[riverIndex].temp_f = doc["weather"]["temp_f"] | 0.0;
  riverData[riverIndex].wind_mph = doc["weather"]["wind_mph"] | 0.0;
  riverData[riverIndex].qpf_today = doc["qpf"]["today"] | 0.0;
  riverData[riverIndex].qpf_day3 = doc["qpf"]["day3"] | 0.0;
  riverData[riverIndex].in_range = doc["in_range"] | false;
  riverData[riverIndex].last_update = millis();

  Serial.print(F("  "));
  Serial.print(riverData[riverIndex].name);
  Serial.print(F(": "));
  Serial.print(riverData[riverIndex].cfs);
  Serial.print(F(" cfs "));
  Serial.println(riverData[riverIndex].trend);
}

void drawMainScreen() {
  tft.fillScreen(BLACK);

  // Header
  tft.fillRect(0, 0, 320, 20, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  tft.setCursor(50, 3);
  tft.println(F("River Monitor"));

  // Draw 6 river boxes (3x2 grid)
  // Each box: 106x106 pixels
  // Layout: 3 columns, 2 rows

  for (int i = 0; i < 6; i++) {
    int col = i % 3;
    int row = i / 3;
    int x = col * 107;
    int y = 25 + (row * 108);

    drawRiverBox(x, y, i);
  }

  // Footer with update time
  tft.setTextSize(1);
  tft.setTextColor(GRAY);
  tft.setCursor(5, 230);
  tft.print(F("Updated: "));
  tft.print(millis() / 1000);
  tft.print(F("s"));
}

void drawRiverBox(int x, int y, int riverIndex) {
  RiverData* river = &riverData[riverIndex];

  // Determine box color based on flow status
  uint16_t borderColor = GRAY;
  uint16_t bgColor = BLACK;

  if (river->in_range) {
    borderColor = RED;
    bgColor = 0x1800; // Dark red
  } else if (river->cfs > 0) {
    borderColor = GREEN;
  }

  // Draw box border and background
  tft.fillRect(x, y, 106, 106, bgColor);
  tft.drawRect(x, y, 106, 106, borderColor);
  tft.drawRect(x+1, y+1, 104, 104, borderColor);

  // River name (truncated)
  tft.setTextSize(1);
  tft.setTextColor(WHITE);
  tft.setCursor(x + 3, y + 3);
  char shortName[15];
  truncateName(river->name, shortName, 14);
  tft.println(shortName);

  // Flow (CFS)
  tft.setTextSize(2);
  uint16_t flowColor = river->in_range ? YELLOW : CYAN;
  tft.setTextColor(flowColor);
  tft.setCursor(x + 3, y + 18);
  if (river->cfs < 1000) {
    tft.print(river->cfs, 0);
  } else {
    tft.print(river->cfs / 1000.0, 1);
    tft.print(F("k"));
  }
  tft.setTextSize(1);
  tft.print(F(" cfs"));

  // Trend arrow
  tft.setTextSize(2);
  tft.setCursor(x + 3, y + 38);
  if (strstr(river->trend, "rising") || strstr(river->trend, "^")) {
    tft.setTextColor(ORANGE);
    tft.print(F("^"));
  } else if (strstr(river->trend, "falling") || strstr(river->trend, "v")) {
    tft.setTextColor(BLUE);
    tft.print(F("v"));
  } else {
    tft.setTextColor(GREEN);
    tft.print(F("-"));
  }

  // Temperature
  tft.setTextSize(1);
  tft.setTextColor(WHITE);
  tft.setCursor(x + 3, y + 60);
  tft.print(F("Temp:"));
  if (river->temp_f > 0) {
    uint16_t tempColor = WHITE;
    if (river->temp_f < 55) tempColor = CYAN;
    if (river->temp_f > 75) tempColor = ORANGE;
    tft.setTextColor(tempColor);
    tft.print(river->temp_f, 0);
    tft.print(F("F"));
  } else {
    tft.print(F("--"));
  }

  // Wind
  tft.setTextColor(WHITE);
  tft.setCursor(x + 3, y + 72);
  tft.print(F("Wind:"));
  if (river->wind_mph >= 0) {
    uint16_t windColor = river->wind_mph > 10 ? YELLOW : WHITE;
    tft.setTextColor(windColor);
    tft.print(river->wind_mph, 0);
    tft.print(F("mph"));
  } else {
    tft.print(F("--"));
  }

  // Rainfall forecast
  tft.setTextColor(CYAN);
  tft.setCursor(x + 3, y + 84);
  tft.print(F("Rain:"));
  if (river->qpf_today > 0 || river->qpf_day3 > 0) {
    tft.print(river->qpf_today, 1);
    tft.print(F("/"));
    tft.print(river->qpf_day3, 1);
    tft.print(F("\""));
  } else {
    tft.print(F("0\""));
  }

  // Status indicator dot
  int dotX = x + 95;
  int dotY = y + 5;
  uint16_t dotColor = river->in_range ? RED : DARKGREEN;
  tft.fillCircle(dotX, dotY, 4, dotColor);
  tft.drawCircle(dotX, dotY, 4, WHITE);
}

void truncateName(const char* fullName, char* shortName, int maxLen) {
  // Truncate long river names for display
  int len = strlen(fullName);
  if (len <= maxLen) {
    strcpy(shortName, fullName);
  } else {
    strncpy(shortName, fullName, maxLen - 2);
    shortName[maxLen - 2] = '.';
    shortName[maxLen - 1] = '.';
    shortName[maxLen] = '\0';
  }
}
