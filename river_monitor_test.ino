/*
 * USGS River Monitor - TEST VERSION (No WiFi Required)
 * For ELEGOO UNO R3 with 2.8" TFT Touch Screen (320x240)
 *
 * This version uses MOCK DATA to test the display without WiFi
 * Perfect for testing your TFT screen and layout before WiFi arrives
 *
 * Features demonstrated:
 * - 6-river grid layout
 * - Color-coded flow status (red=high, green=normal)
 * - Trend arrows (up/down/steady)
 * - Temperature and wind data with color alerts
 * - Rainfall forecast display
 * - Auto-cycling through different scenarios
 */

#include <SPFD5408_Adafruit_GFX.h>
#include <SPFD5408_Adafruit_TFTLCD.h>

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
unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 10000; // 10 seconds for demo
int scenarioIndex = 0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("USGS River Monitor - TEST MODE"));
  Serial.println(F("No WiFi required - using mock data"));

  // Initialize TFT
  tft.reset();
  uint16_t identifier = tft.readID();

  Serial.print(F("TFT Driver ID: 0x"));
  Serial.println(identifier, HEX);

  tft.begin(identifier);
  tft.setRotation(1); // Landscape mode

  Serial.println(F("Display initialized"));

  // Draw splash screen
  drawSplashScreen();
  delay(3000);

  // Load initial mock data
  loadMockData(0);

  // Draw main display
  drawMainScreen();

  Serial.println(F("Display ready! Will cycle scenarios every 10 seconds..."));
}

void loop() {
  unsigned long currentMillis = millis();

  // Update display every 10 seconds with different scenarios
  if (currentMillis - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = currentMillis;
    scenarioIndex = (scenarioIndex + 1) % 4; // Cycle through 4 scenarios

    Serial.print(F("\n=== Scenario "));
    Serial.print(scenarioIndex + 1);
    Serial.println(F(" ==="));

    loadMockData(scenarioIndex);
    drawMainScreen();
  }

  delay(100);
}

void loadMockData(int scenario) {
  // Scenario 0: Normal conditions
  // Scenario 1: High flow / runnable conditions
  // Scenario 2: Rising water after rain
  // Scenario 3: Low flow / cold weather

  switch (scenario) {
    case 0: // Normal conditions
      Serial.println(F("Normal flow conditions"));
      setRiverData(0, "Locust Fork", 150, "steady", 62, 5, 0.0, 0.2, false);
      setRiverData(1, "Town Creek", 45, "steady", 58, 12, 0.1, 0.0, false);
      setRiverData(2, "South Sauty", 12, "falling", 60, 3, 0.0, 0.0, false);
      setRiverData(3, "Tellico River", 220, "rising", 55, 8, 0.5, 1.2, false);
      setRiverData(4, "Little River Canyon", 22, "steady", 59, 0, 0.0, 0.18, false);
      setRiverData(5, "Short Creek", 8, "steady", 61, 2, 0.0, 0.0, false);
      break;

    case 1: // High flow / runnable
      Serial.println(F("HIGH FLOW - Runnable conditions!"));
      setRiverData(0, "Locust Fork", 2500, "rising", 68, 8, 0.8, 0.5, true);
      setRiverData(1, "Town Creek", 180, "rising", 65, 15, 1.2, 0.3, true);
      setRiverData(2, "South Sauty", 95, "rising", 67, 12, 0.6, 0.0, true);
      setRiverData(3, "Tellico River", 850, "rising", 64, 10, 1.5, 0.8, true);
      setRiverData(4, "Little River Canyon", 450, "rising", 66, 5, 0.4, 0.2, true);
      setRiverData(5, "Short Creek", 125, "rising", 69, 18, 0.9, 0.1, true);
      break;

    case 2: // Rising after rain
      Serial.println(F("Rising water - Rain forecast"));
      setRiverData(0, "Locust Fork", 450, "rising", 58, 14, 1.5, 2.1, false);
      setRiverData(1, "Town Creek", 88, "rising", 56, 16, 1.8, 1.9, false);
      setRiverData(2, "South Sauty", 35, "rising", 57, 11, 1.2, 1.5, false);
      setRiverData(3, "Tellico River", 520, "rising", 54, 9, 2.1, 2.8, true);
      setRiverData(4, "Little River Canyon", 180, "rising", 55, 7, 1.3, 1.7, false);
      setRiverData(5, "Short Creek", 45, "rising", 59, 13, 1.0, 1.2, false);
      break;

    case 3: // Low flow / cold
      Serial.println(F("Low flow - Cold conditions"));
      setRiverData(0, "Locust Fork", 42, "falling", 45, 2, 0.0, 0.0, false);
      setRiverData(1, "Town Creek", 18, "falling", 43, 1, 0.0, 0.0, false);
      setRiverData(2, "South Sauty", 5, "falling", 48, 0, 0.0, 0.0, false);
      setRiverData(3, "Tellico River", 95, "steady", 42, 4, 0.0, 0.1, false);
      setRiverData(4, "Little River Canyon", 8, "falling", 46, 1, 0.0, 0.0, false);
      setRiverData(5, "Short Creek", 3, "falling", 44, 0, 0.0, 0.0, false);
      break;
  }
}

void setRiverData(int index, const char* name, float cfs, const char* trend,
                  float temp, float wind, float qpf_today, float qpf_day3, bool in_range) {
  strlcpy(riverData[index].name, name, sizeof(riverData[index].name));
  riverData[index].cfs = cfs;
  strlcpy(riverData[index].trend, trend, sizeof(riverData[index].trend));
  riverData[index].temp_f = temp;
  riverData[index].wind_mph = wind;
  riverData[index].qpf_today = qpf_today;
  riverData[index].qpf_day3 = qpf_day3;
  riverData[index].in_range = in_range;
  riverData[index].last_update = millis();

  Serial.print(F("  "));
  Serial.print(name);
  Serial.print(F(": "));
  Serial.print(cfs, 0);
  Serial.print(F(" cfs "));
  Serial.print(trend);
  if (in_range) Serial.print(F(" [RUNNABLE]"));
  Serial.println();
}

void drawSplashScreen() {
  tft.fillScreen(BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(3);
  tft.setCursor(40, 60);
  tft.println(F("USGS River"));
  tft.setCursor(60, 95);
  tft.println(F("Monitor"));

  tft.setTextSize(2);
  tft.setCursor(55, 140);
  tft.println(F("TEST MODE"));

  tft.setTextSize(1);
  tft.setCursor(80, 170);
  tft.println(F("No WiFi Required"));
  tft.setCursor(70, 185);
  tft.println(F("Using Mock Data"));

  Serial.println(F("Splash screen displayed"));
}

void drawMainScreen() {
  tft.fillScreen(BLACK);

  // Header
  tft.fillRect(0, 0, 320, 20, BLUE);
  tft.setTextColor(WHITE);
  tft.setTextSize(2);
  tft.setCursor(35, 3);
  tft.print(F("River Monitor"));

  // Add TEST MODE indicator
  tft.setTextSize(1);
  tft.setCursor(235, 6);
  tft.setTextColor(YELLOW);
  tft.print(F("[TEST]"));

  // Draw 6 river boxes (3x2 grid)
  // Each box: 106x106 pixels
  for (int i = 0; i < 6; i++) {
    int col = i % 3;
    int row = i / 3;
    int x = col * 107;
    int y = 25 + (row * 108);

    drawRiverBox(x, y, i);
  }

  // Footer with scenario info
  tft.setTextSize(1);
  tft.setTextColor(GRAY);
  tft.setCursor(5, 230);
  tft.print(F("Scenario "));
  tft.print(scenarioIndex + 1);
  tft.print(F("/4 | Updates: "));
  tft.print(millis() / 1000);
  tft.print(F("s"));

  Serial.println(F("Screen updated"));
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
