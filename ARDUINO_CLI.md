# Arduino CLI Quick Reference

Quick command reference for using `arduino-cli` with the USGS River Monitor display.

## 📖 Related Documentation

- **[README.md](README.md)** - Full project documentation with features and detailed setup guides
- **[SETUP_SUMMARY.md](SETUP_SUMMARY.md)** - Quick reference with essential commands and screenshots
- **ARDUINO_CLI.md** (this file) - Complete arduino-cli command reference

**First time setup?** Start with [SETUP_SUMMARY.md](SETUP_SUMMARY.md) for a quick walkthrough!

## Prerequisites

Install arduino-cli if you haven't already:
```bash
# Linux
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh

# macOS (Homebrew)
brew install arduino-cli

# Update core index
arduino-cli core update-index
arduino-cli core install arduino:avr
```

## Test Version (No WiFi)

### Install Libraries
```bash
arduino-cli lib install "Adafruit GFX Library"
arduino-cli lib install "Adafruit TFTLCD Library"
```

### Compile & Upload
```bash
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display

# IMPORTANT: Temporarily disable other .ino files
# Arduino compiles ALL .ino files in a directory together
mv river_monitor.ino river_monitor.ino.disabled
mv river_monitor_test.ino river_monitor_test.ino.disabled

# Find your Arduino port
arduino-cli board list

# Compile
arduino-cli compile --fqbn arduino:avr:uno arduino-display.ino

# Upload (replace /dev/ttyACM0 with your actual port)
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno arduino-display.ino

# Monitor output
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600

# Re-enable other sketches when done
mv river_monitor.ino.disabled river_monitor.ino
mv river_monitor_test.ino.disabled river_monitor_test.ino
```

## Full Version (WiFi)

### Install All Libraries
```bash
arduino-cli lib install "Adafruit GFX Library"
arduino-cli lib install "Adafruit TFTLCD Library"
arduino-cli lib install "WiFiNINA"
arduino-cli lib install "ArduinoJson"
```

### Configure WiFi
Edit `river_monitor.ino` and set your WiFi credentials:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
```

### Compile & Upload
```bash
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display

# Compile
arduino-cli compile --fqbn arduino:avr:uno river_monitor.ino

# Upload
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno river_monitor.ino

# Monitor output
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

## Useful Commands

### Find Arduino Port
```bash
# List all connected boards
arduino-cli board list

# Example output:
# Port         Protocol Type              Board Name  FQBN            Core
# /dev/ttyACM0 serial   Serial Port (USB) Arduino Uno arduino:avr:uno arduino:avr
```

### Check Installed Libraries
```bash
arduino-cli lib list
```

### Search for Libraries
```bash
arduino-cli lib search SPFD5408
arduino-cli lib search WiFiNINA
arduino-cli lib search ArduinoJson
```

### Update Libraries
```bash
arduino-cli lib upgrade
```

### Verbose Compilation (for debugging)
```bash
arduino-cli compile --fqbn arduino:avr:uno river_monitor_test.ino --verbose
```

### Verify Without Uploading
```bash
arduino-cli compile --fqbn arduino:avr:uno river_monitor_test.ino --verify
```

## Common Port Names by Platform

### Linux
- `/dev/ttyACM0` - Most common for Arduino UNO
- `/dev/ttyUSB0` - Some clone boards or USB-serial adapters
- `/dev/ttyACM1`, `/dev/ttyUSB1`, etc. - If multiple devices connected

**Tip**: Check with `ls /dev/tty*` before and after connecting Arduino

### macOS
- `/dev/cu.usbmodem14201` - Common pattern for genuine Arduino
- `/dev/cu.usbserial-*` - FTDI-based boards
- `/dev/cu.wchusbserial*` - CH340-based clone boards

**Tip**: Use tab completion: `arduino-cli upload -p /dev/cu.usb<TAB>`

### Windows
- `COM3`, `COM4`, `COM5`, etc.
- Check in Device Manager → Ports (COM & LPT)

## Important: Multiple .ino Files in Same Directory

Arduino IDE and arduino-cli compile **ALL** `.ino` files in a directory together as a single sketch. This can cause compilation errors when files have conflicting dependencies.

**The Problem:**
- `arduino-display.ino` - Test version (no WiFi, minimal libraries)
- `river_monitor.ino` - Full version (requires WiFi, JSON libraries)
- `river_monitor_test.ino` - Alternative test version

When you try to compile one, Arduino tries to compile all three together, causing errors like:
```
fatal error: WiFiNINA.h: No such file or directory
```

**The Solution:**
Temporarily disable sketches you're not using by renaming them:
```bash
# To compile test version (arduino-display.ino)
mv river_monitor.ino river_monitor.ino.disabled
mv river_monitor_test.ino river_monitor_test.ino.disabled

# Compile your target sketch
arduino-cli compile --fqbn arduino:avr:uno arduino-display.ino

# Re-enable when done
mv river_monitor.ino.disabled river_monitor.ino
mv river_monitor_test.ino.disabled river_monitor_test.ino
```

**Alternative:** Create separate directories for each sketch (best practice for production).

## Troubleshooting

### Permission Denied (Linux)
```bash
# Add your user to dialout group
sudo usermod -a -G dialout $USER

# Then log out and back in, or:
newgrp dialout
```

### Board Not Found
```bash
# Make sure Arduino is connected
arduino-cli board list

# Try resetting the Arduino (press reset button)

# Check USB cable (some cables are power-only, not data)
```

### Library Not Found During Compile
```bash
# Update library index
arduino-cli lib update-index

# Search for library
arduino-cli lib search "library name"

# Install with exact name from search results
arduino-cli lib install "Exact Library Name"
```

### Monitor Won't Connect
```bash
# Make sure no other program is using the serial port
# Close Arduino IDE serial monitor if open
# Kill any other monitor processes:
pkill -f "arduino-cli monitor"

# Then try again:
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

## One-Liner Workflows

### Test Display (Quick)
```bash
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display && \
mv river_monitor.ino river_monitor.ino.disabled && \
mv river_monitor_test.ino river_monitor_test.ino.disabled && \
arduino-cli compile --fqbn arduino:avr:uno arduino-display.ino && \
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno arduino-display.ino && \
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

### Full Version (WiFi)
```bash
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display && \
arduino-cli compile --fqbn arduino:avr:uno river_monitor.ino && \
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno river_monitor.ino && \
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

### Auto-Detect Port (Linux/macOS)
```bash
cd /chanslor/mdc/YOUTUBE/chanslor-usgs-river-levels/arduino-display && \
mv river_monitor.ino river_monitor.ino.disabled && \
mv river_monitor_test.ino river_monitor_test.ino.disabled && \
PORT=$(arduino-cli board list | grep "arduino:avr:uno" | awk '{print $1}') && \
arduino-cli compile --fqbn arduino:avr:uno arduino-display.ino && \
arduino-cli upload -p $PORT --fqbn arduino:avr:uno arduino-display.ino && \
arduino-cli monitor -p $PORT -c baudrate=9600
```

## Exit Monitor Mode

To exit the serial monitor, press:
- `Ctrl+C` (stops monitoring)

## Configuration File

You can create `arduino-cli.yaml` in the project directory to set defaults:

```yaml
board_manager:
  additional_urls: []

daemon:
  port: "50051"

directories:
  data: ~/.arduino15
  downloads: ~/.arduino15/staging
  user: ~/Arduino

library:
  enable_unsafe_install: false

logging:
  level: info
  format: text

metrics:
  enabled: false

sketch:
  always_export_binaries: false

updater:
  enable_notification: true
```

## Learn More

Official arduino-cli documentation:
- https://arduino.github.io/arduino-cli/
- Command reference: https://arduino.github.io/arduino-cli/commands/arduino-cli/

---

**Quick Test**: `arduino-cli version` should show your installed version
