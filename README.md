# USGS River Monitor - Arduino Display

Real-time 6-river monitoring display for ELEGOO UNO R3 with 2.8" TFT Touch Screen (320x240).

## 📖 Documentation Quick Links

- **[SETUP_SUMMARY.md](SETUP_SUMMARY.md)** - Quick reference guide with commands and screenshots
- **[ARDUINO_CLI.md](ARDUINO_CLI.md)** - Complete arduino-cli command reference and troubleshooting
- **README.md** (this file) - Full project documentation

**New to arduino-cli?** Start with [SETUP_SUMMARY.md](SETUP_SUMMARY.md) for a quick walkthrough!

## Quick Start - Testing Without WiFi

**Don't have WiFi yet?** Use `river_monitor_test.ino` to test your display immediately!

1. **Open** `river_monitor_test.ino` in Arduino IDE
2. **Install only** SPFD5408 libraries (no WiFi or JSON libraries needed)
3. **Upload** to your Arduino UNO R3 with TFT shield attached
4. **Watch** the display cycle through 4 different river scenarios every 10 seconds

This test version uses mock data and demonstrates all visual features without requiring network connectivity. Perfect for verifying your hardware works before the WiFi module arrives!

See [Testing Without WiFi](#testing-without-wifi) section below for details.

## Features

- **6-River Grid Display** - Shows all monitored rivers in a 3x2 grid layout
- **Color-Coded Status** - Red border for high flow, green for normal, gray for inactive
- **Trend Indicators** - Visual arrows showing rising (^), falling (v), or steady (-) trends
- **Weather Data** - Temperature and wind speed for each location
- **Rainfall Forecast** - 3-day precipitation outlook (today / day 3)
- **Auto-Refresh** - Updates every 60 seconds via API
- **Visual Alerts**:
  - Red box background when river is in "runnable" range
  - Yellow/orange text for high winds (>10 mph) or warm temps (>75°F)
  - Cyan text for cold temps (<55°F)
  - Status indicator dot (red=high, green=normal)

## Display Layout

```
┌─────────────────────────────────────────────────────┐
│              River Monitor (Header)                 │
├─────────────┬─────────────┬─────────────────────────┤
│ Locust Fork │ Town Creek  │ South Sauty             │
│ 150 cfs     │ 45 cfs      │ 12 cfs                  │
│ ^ rising    │ - steady    │ v falling               │
│ Temp: 62F   │ Temp: 58F   │ Temp: 60F               │
│ Wind: 5mph  │ Wind: 12mph │ Wind: 3mph              │
│ Rain: 0.0/0.2" Rain: 0.1/0.0" Rain: 0.0/0.0"       │
├─────────────┼─────────────┼─────────────────────────┤
│ Tellico R.  │ Little R..  │ Short Creek             │
│ 220 cfs     │ 22 cfs      │ 8 cfs                   │
│ ^ rising    │ - steady    │ - steady                │
│ Temp: 55F   │ Temp: 59F   │ Temp: 61F               │
│ Wind: 8mph  │ Wind: 0mph  │ Wind: 2mph              │
│ Rain: 0.5/1.2" Rain: 0.0/0.18" Rain: 0.0/0.0"      │
└─────────────┴─────────────┴─────────────────────────┘
```

## Display Screenshots

Here's what the actual display looks like on the ELEGOO UNO R3 with 2.8" TFT shield:

### Test Mode - Scenario 1 (Normal Conditions)
![Screen Test 01](screen-test01.jpg)
*Shows all 6 rivers with normal flow conditions, green borders, and mixed trend indicators.*

### Test Mode - Scenario 2 (High Flow Alert)
![Screen Test 02](screen-test02.jpg)
*Demonstrates high flow conditions with red borders, red backgrounds, and yellow CFS numbers indicating runnable rivers.*

The display cycles through 4 different scenarios every 10 seconds in test mode, demonstrating:
- Color-coded status indicators
- Trend arrows (rising/falling/steady)
- Temperature and wind data
- Rainfall forecasts
- Real-time visual feedback

## Hardware Requirements

- **ELEGOO UNO R3** board (Arduino UNO compatible)
- **2.8" TFT LCD Touch Shield** (320x240, SPFD5408 driver)
- **WiFi Shield** (or Arduino with built-in WiFi like WiFi Rev2/MKR WiFi 1010)
  - For UNO R3: Use Arduino WiFi Shield or ESP8266/ESP32 as WiFi module
  - Alternative: Use Ethernet Shield if WiFi not available

## Pin Configuration

The TFT shield mounts directly on top of the Arduino UNO R3:

```
TFT Pin  → Arduino Pin
LCD_CS   → A3
LCD_CD   → A2
LCD_WR   → A1
LCD_RD   → A0
LCD_RESET→ A4
```

**Note**: The shield uses analog pins A0-A4, leaving digital pins available for WiFi module if using separate WiFi adapter.

## Required Libraries

Install these libraries via Arduino IDE Library Manager:

1. **SPFD5408** (Adafruit GFX + TFTLCD for SPFD5408 driver)
   - Search: "SPFD5408"
   - Install both "SPFD5408_Adafruit_GFX" and "SPFD5408_Adafruit_TFTLCD"

2. **WiFiNINA** (for WiFi-enabled Arduino boards)
   - Search: "WiFiNINA"
   - Alternative: Use `WiFi.h` for older WiFi shields or `ESP8266WiFi.h` for ESP8266

3. **ArduinoJson** (JSON parsing)
   - Search: "ArduinoJson"
   - Version 6.x recommended

## WiFi Setup

### Option 1: Arduino WiFi Rev2 / MKR WiFi 1010
These boards have built-in WiFi. The sketch uses `WiFiNINA` library which is compatible.

### Option 2: Arduino UNO R3 + WiFi Shield
If using Arduino WiFi Shield, ensure `WiFiNINA` library is installed (or use legacy `WiFi.h` and modify sketch).

### Option 3: ESP8266/ESP32 as WiFi Module
You can use an ESP8266 or ESP32 as a WiFi co-processor via AT commands, but this requires significant code changes. Consider using an ESP32 standalone instead.

## Installation & Setup

### 1. Install Libraries

**Using Arduino IDE:**
- Open Arduino IDE → Tools → Manage Libraries
- Install: Adafruit GFX Library, Adafruit TFTLCD Library, WiFiNINA, ArduinoJson

**Using arduino-cli:**
```bash
arduino-cli lib install "Adafruit GFX Library"
arduino-cli lib install "Adafruit TFTLCD Library"
arduino-cli lib install "WiFiNINA"
arduino-cli lib install "ArduinoJson"
```

**→ See [ARDUINO_CLI.md](ARDUINO_CLI.md) for complete arduino-cli workflow examples**

### 2. Configure WiFi Credentials

Edit `river_monitor.ino` lines 46-47:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
```

### 3. Upload Sketch

**Using Arduino IDE:**
- Connect Arduino via USB
- Select Board: Tools → Board → Arduino UNO
- Select Port: Tools → Port → (your Arduino port)
- Click Upload

**Using arduino-cli:**
```bash
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display

# Find your Arduino port
arduino-cli board list

# Compile
arduino-cli compile --fqbn arduino:avr:uno river_monitor.ino

# Upload (replace /dev/ttyACM0 with your port)
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno river_monitor.ino

# Monitor serial output
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

### 4. Monitor Serial Output

**Using Arduino IDE:**
- Open Serial Monitor (Tools → Serial Monitor)
- Set baud rate to 9600
- Watch connection status and API responses

**Using arduino-cli:**
```bash
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

## Usage

1. **Power On**: The display shows a splash screen, then connects to WiFi
2. **Initial Load**: Fetches data for all 6 rivers (takes ~5-10 seconds)
3. **Main Display**: Shows 6-river grid with live data
4. **Auto-Update**: Refreshes every 60 seconds automatically

## Display Elements Explained

Each river box shows:

- **Name**: River name (truncated if long)
- **Flow**: Current discharge in CFS (cubic feet per second)
  - Shows as "1.2k" for values over 1000
  - Yellow color if river is in runnable range
- **Trend**: Arrow indicator
  - `^` (orange) = Rising
  - `v` (blue) = Falling
  - `-` (green) = Steady
- **Temp**: Current temperature
  - Cyan for cold (<55°F)
  - Orange for warm (>75°F)
- **Wind**: Wind speed
  - Yellow if >10 mph (caution for paddling)
- **Rain**: Precipitation forecast
  - Format: "today / day3" in inches
- **Status Dot**: Circle in top-right corner
  - Red = High flow (in runnable range)
  - Green = Normal flow

## Box Color Coding

- **Red Border + Dark Red Background**: River is in runnable range (HIGH FLOW)
- **Green Border**: River has normal flow
- **Gray Border**: River data not available or inactive

## Troubleshooting

### WiFi Connection Failed
- Check SSID and password in code
- Ensure WiFi network is 2.4GHz (many Arduino WiFi modules don't support 5GHz)
- Move Arduino closer to router

### TFT Display Blank/Garbled
- Ensure shield is firmly seated on Arduino pins
- Check that correct TFT driver is installed (SPFD5408)
- Try adjusting TFT reset timing in code

### API Data Not Showing
- Check Serial Monitor for HTTP response codes
- Verify internet connection is working
- Test API endpoint in browser: https://docker-blue-sound-1751.fly.dev/api/river-levels/02399200

### JSON Parse Errors
- Ensure ArduinoJson v6.x is installed
- Check Serial Monitor for specific error messages
- API might be temporarily down - wait and retry

### Memory Issues
If Arduino runs out of memory (random crashes/freezes):
- Reduce `StaticJsonDocument<1024>` buffer size to 768 or 512
- Shorten river names in data structure
- Reduce update frequency to save memory on HTTP buffers

## API Endpoints Used

The sketch fetches data from:
```
https://docker-blue-sound-1751.fly.dev/api/river-levels/{site_id}
```

Rivers monitored:
- `02455000` - Locust Fork
- `03572900` - Town Creek
- `03572690` - South Sauty
- `03518500` - Tellico River
- `02399200` - Little River Canyon
- `1` - Short Creek

## Customization

### Change Update Interval
Edit line 66:
```cpp
const unsigned long UPDATE_INTERVAL = 60000; // milliseconds (60s)
```

### Modify River List
Edit the `rivers[]` array (lines 51-58) with different USGS site IDs from the API.

### Adjust Display Colors
Modify color definitions (lines 30-41) to change appearance.

### Change Screen Orientation
Edit line 80:
```cpp
tft.setRotation(1); // 0=portrait, 1=landscape, 2=reverse portrait, 3=reverse landscape
```

## Power Consumption

- TFT Display: ~100-150mA
- Arduino UNO: ~50mA
- WiFi Module: ~70-150mA
- **Total**: ~220-350mA @ 5V (1-2W)

For battery operation, consider using a USB power bank (5V output).

## Future Enhancements

Potential improvements:
- Touch screen support for selecting individual rivers
- Graphical trend charts
- Audio/visual alerts when rivers reach target levels
- SD card logging of historical data
- Automatic screen dimming/sleep mode

## License

This sketch is part of the USGS River Monitor project. See main project README for license information.

## Testing Without WiFi

### Step-by-Step Guide

**File**: `river_monitor_test.ino`

This test version requires NO WiFi, NO network connectivity - just your Arduino UNO R3 with the TFT shield!

#### 1. Install Required Libraries

Only need the display libraries (skip WiFi and JSON for testing):

**Using Arduino IDE:**
- Open Arduino IDE → Tools → Manage Libraries
- Search and install:
  - **Adafruit GFX Library**
  - **Adafruit TFTLCD Library**

**Using arduino-cli:**
```bash
# Install required libraries
arduino-cli lib install "Adafruit GFX Library"
arduino-cli lib install "Adafruit TFTLCD Library"
```

**→ See [ARDUINO_CLI.md](ARDUINO_CLI.md) for complete arduino-cli documentation**

#### 2. Connect Hardware

1. Plug the 2.8" TFT shield directly onto your Arduino UNO R3
2. Make sure all pins are seated properly
3. Connect Arduino to computer via USB cable

#### 3. Upload Test Sketch

**Using Arduino IDE:**
1. Open `river_monitor_test.ino` in Arduino IDE
2. Select **Board**: Tools → Board → Arduino UNO
3. Select **Port**: Tools → Port → (your Arduino COM port)
4. Click **Upload** button (right arrow icon)

**Using arduino-cli:**
```bash
# Navigate to the arduino-display directory
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display

# IMPORTANT: Temporarily disable other .ino files to avoid conflicts
# Arduino compiles ALL .ino files in a directory together
mv river_monitor.ino river_monitor.ino.disabled
mv river_monitor_test.ino river_monitor_test.ino.disabled

# Find your Arduino port (Linux example)
arduino-cli board list

# Compile the sketch (now using arduino-display.ino)
arduino-cli compile --fqbn arduino:avr:uno arduino-display.ino

# Upload to board (replace /dev/ttyACM0 with your port)
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno arduino-display.ino

# Monitor serial output
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600

# Re-enable other sketches when done
mv river_monitor.ino.disabled river_monitor.ino
mv river_monitor_test.ino.disabled river_monitor_test.ino
```

**Common port names:**
- Linux: `/dev/ttyACM0` or `/dev/ttyUSB0`
- macOS: `/dev/cu.usbmodem*` or `/dev/cu.usbserial*`
- Windows: `COM3`, `COM4`, etc.

#### 4. Open Serial Monitor

1. Tools → Serial Monitor (or Ctrl+Shift+M)
2. Set baud rate to **9600** (bottom right dropdown)
3. You should see:
   ```
   USGS River Monitor - TEST MODE
   No WiFi required - using mock data
   TFT Driver ID: 0x9341
   Display initialized
   Splash screen displayed

   === Scenario 1 ===
   Normal flow conditions
     Locust Fork: 150 cfs steady
     Town Creek: 45 cfs steady
     ...
   ```

#### 5. Watch the Display

The screen will show:

1. **Splash Screen** (3 seconds):
   - Blue background
   - "USGS River Monitor"
   - "TEST MODE"
   - "No WiFi Required"

2. **Main Display** (auto-cycling every 10 seconds):
   - 6 river boxes in 3x2 grid
   - "[TEST]" indicator in header
   - Scenario counter at bottom

#### 6. Test Scenarios

The display automatically cycles through 4 scenarios every 10 seconds:

**Scenario 1: Normal Conditions**
- All rivers showing typical flow
- Green borders (normal flow)
- Mixed trends (rising/falling/steady)
- Moderate temperatures and wind

**Scenario 2: HIGH FLOW - Runnable!**
- All rivers in "runnable" range
- RED borders and dark red backgrounds
- Yellow CFS numbers (alert mode)
- Rising arrows (orange)
- Red status dots

**Scenario 3: Rising After Rain**
- Increased flow from recent rainfall
- Rising trend arrows
- High QPF values (1.5-2.8")
- Some rivers runnable, some approaching
- High wind warnings (yellow)

**Scenario 4: Low Flow - Cold**
- Low CFS values
- Falling trends (blue arrows)
- Cold temperatures (cyan text <55°F)
- No rain forecast
- Green borders (normal, just low)

#### 7. What to Look For

Verify these visual elements work correctly:

- [ ] **Display shows content** (not blank or white screen)
- [ ] **Colors are correct** (not inverted or garbled)
- [ ] **Text is readable** (proper orientation)
- [ ] **Borders draw properly** (green/red boxes)
- [ ] **Scenarios auto-cycle** (every 10 seconds)
- [ ] **Serial Monitor shows updates** (scenario changes)
- [ ] **Status dots visible** (red/green circles in corners)
- [ ] **Color alerts work**:
  - Red backgrounds when "in_range" = true
  - Cyan for cold temps (<55°F)
  - Orange for warm temps (>75°F)
  - Yellow for high winds (>10 mph)

### Troubleshooting Test Mode

**Display is blank/white:**
- Check shield is fully seated on Arduino pins
- Try unplugging and re-plugging USB power
- Verify Adafruit GFX Library and Adafruit TFTLCD Library are installed
- Check driver compatibility (ELEGOO 2.8" shields typically use ILI9341 or SPFD5408 chips)

**Display shows garbage/random pixels:**
- Shield may not be compatible - check driver chip marking
- Try adding delay in setup(): `delay(1000);` before `tft.begin()`

**No Serial Monitor output:**
- Check baud rate is set to 9600
- Verify correct COM port is selected
- Try resetting Arduino (button on board)

**Sketch won't compile:**
- Make sure you're opening `arduino-display.ino` (the test version)
- Verify Adafruit GFX Library and Adafruit TFTLCD Library are installed
- DO NOT install WiFiNINA or ArduinoJson for test version
- If using arduino-cli: Disable other .ino files (see upload instructions above)

**Display orientation wrong:**
- Edit line 80: try `tft.setRotation(0);` through `tft.setRotation(3);`
- Orientation 1 = landscape (320x240)

### Next Steps After Testing

Once you verify the test display works:

1. **WiFi arrives** → Switch to `river_monitor.ino`
2. **Install additional libraries** (WiFiNINA, ArduinoJson)
3. **Configure WiFi credentials** in sketch
4. **Upload WiFi version** to get live data

The test version confirms your hardware is working properly before adding WiFi complexity!

**→ See [SETUP_SUMMARY.md](SETUP_SUMMARY.md) for a condensed quick-start guide with all essential commands**

---

## Additional Documentation

- **[SETUP_SUMMARY.md](SETUP_SUMMARY.md)** - Quick reference with key commands and troubleshooting
- **[ARDUINO_CLI.md](ARDUINO_CLI.md)** - Complete arduino-cli command reference, one-liners, and advanced usage

## Support

For issues or questions:
- Check **[SETUP_SUMMARY.md](SETUP_SUMMARY.md)** for common fixes
- Check Serial Monitor output for debugging info
- Verify API is working: https://docker-blue-sound-1751.fly.dev/api
- Review **[ARDUINO_CLI.md](ARDUINO_CLI.md)** for detailed troubleshooting

---

**Display Update**: Every 60 seconds (WiFi version) / 10 seconds (test version)
**API Source**: docker-blue-sound-1751.fly.dev
**Screen Size**: 320x240 pixels (2.8" diagonal)
