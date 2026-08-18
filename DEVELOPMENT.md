# Development Guide

## Project Structure

```
NO-WATCHING/
├── platformio.ini           # PlatformIO configuration
├── extra_script.py         # Build post-processing
├── src/
│   └── main.cpp           # Main application
├── include/
│   ├── config.h           # Configuration
│   ├── compass.h          # Compass driver
│   └── gps.h             # GPS driver
├── lib/
│   └── (dependencies)
├── .gitignore
├── README.md              # User documentation
└── DEVELOPMENT.md         # This file
```

## Development Environment

### Required Tools

1. **PlatformIO Core CLI**
   ```bash
   pip install platformio
   ```

2. **VS Code with PlatformIO Extension** (optional but recommended)
   - Install from Extensions marketplace
   - Provides IDE integration

3. **Python 3.6+**
   ```bash
   python3 --version
   ```

### Environment Variables

```bash
# Optional: Set custom serial port
export PLATFORMIO_PORT=/dev/ttyUSB0

# Optional: Enable verbose output
export PLATFORMIO_VERBOSE=1
```

## Build Process

### Development Build

```bash
# Clean build
platformio run --target clean -e lilygo-t-dongle-s3

# Standard build
platformio run -e lilygo-t-dongle-s3

# Verbose build
platformio run -v -e lilygo-t-dongle-s3
```

### Upload & Debug

```bash
# Upload only
platformio run -t upload -e lilygo-t-dongle-s3

# Build and upload
platformio run -e lilygo-t-dongle-s3

# Monitor serial
platformio device monitor -b 115200 --filter=send_on_enter

# Full development cycle
platformio run -t upload -e lilygo-t-dongle-s3 && \
platformio device monitor -b 115200
```

## Code Architecture

### Main Loop Flow

```
setup()
  ├── Initialize Serial
  ├── Initialize Display
  ├── Initialize I2C & Sensors
  └── Initialize GPS UART

loop()
  ├── updateCompass()           // Read magnetometer
  ├── updateGPS()               // Process GPS data
  ├── calculateDistances()      // Compute distances
  ├── displayCompass()          // Render display
  ├── displayLocationInfo()     // Show alerts
  └── delay(100ms)
```

### Key Classes & Functions

#### Compass Sensor
```cpp
// Updates heading from magnetometer
void updateCompass() {
  // Reads HMC5883L via I2C
  // Calculates heading with declination
  // Updates global currentHeading
}
```

#### GPS Module
```cpp
// Processes GPS data
void updateGPS() {
  // Reads UART1 serial data
  // Decodes NMEA sentences
  // Updates currentLatitude/Longitude
}
```

#### Display Rendering
```cpp
// Renders compass on screen
void displayCompass() {
  // Draws compass circle
  // Draws heading indicator
  // Displays cardinal directions
  // Shows digital heading value
}
```

## Sensor Interface

### HMC5883L Magnetometer

**I2C Address**: 0x1E

**Registers Used**:
- Configuration Register A: 0x00
- Configuration Register B: 0x01
- Mode Register: 0x02
- Data Registers: 0x03-0x08

**Orientation**:
- X-axis: East
- Y-axis: North
- Z-axis: Up

### NEO-6M GPS Module

**UART Configuration**:
- Baud Rate: 9600
- Data Bits: 8
- Stop Bits: 1
- Parity: None

**NMEA Sentence Types**:
- GPGGA: Fix data (position, time, fix quality)
- GPRMC: Recommended Minimum (position, speed)

## Display Interface

### TFT ST7789 Display

**Connection**:
- SPI Interface
- Resolution: 240x280 pixels
- Color Depth: 16-bit (RGB565)

**Libraries**:
- Adafruit_ST7789
- Adafruit_GFX

## Calibration

### Compass Calibration

1. **Hard Iron Offset Calibration**:
   - Rotate device in figure-8 pattern
   - Captures maximum/minimum values per axis
   - Adjusts for local magnetic interference

2. **Soft Iron Offset Calibration**:
   - Corrects for magnetic material distortion
   - Requires matrix calculation
   - Implemented in sensor library

### GPS Accuracy

- Typical Accuracy: ±5-10 meters
- Time to First Fix (cold start): 30-60 seconds
- Time to First Fix (warm start): 5-10 seconds

## Performance Optimization

### Memory Usage

- Total SRAM: 320 KB (PSRAM available)
- Current Usage: ~80%
- Heap: Dynamic allocation

### Power Consumption

| Component | Current | Notes |
|-----------|---------|-------|
| ESP32-S3 | 80mA | Running code |
| Display | 50mA | Backlight active |
| Magnetometer | 0.3mA | Continuous polling |
| GPS | 70mA | Receiving |
| **Total** | **~200mA** | USB powered |

### Optimization Tips

1. Reduce display refresh rate
2. Disable PSRAM cache workaround if not needed
3. Lower GPS polling frequency
4. Use sleep modes when idle

## Extending Functionality

### Adding New Sensors

1. Install library in platformio.ini:
   ```ini
   lib_deps = 
       manufacturer/SensorLibrary@^1.0.0
   ```

2. Include header in main.cpp:
   ```cpp
   #include <NewSensor.h>
   NewSensor sensor;
   ```

3. Initialize in setup():
   ```cpp
   sensor.begin();
   ```

4. Update in loop():
   ```cpp
   sensor.read();
   ```

### Adding Surveillance Database

Create `data/locations.json`:
```json
{
  "locations": [
    {
      "name": "Location Name",
      "latitude": 40.7128,
      "longitude": -74.0060,
      "type": "camera_network"
    }
  ]
}
```

Read in setup():
```cpp
SPIFFS.begin();
File file = SPIFFS.open("/locations.json");
// Parse JSON and populate array
```

## Testing

### Unit Testing

Create `test/test_compass.cpp`:
```cpp
#include <Arduino.h>
#include <unity.h>

void test_heading_calculation() {
    TEST_ASSERT_FLOAT_WITHIN(1.0, expectedHeading, currentHeading);
}

void setup() {
    UNITY_BEGIN();
    RUN_TEST(test_heading_calculation);
    UNITY_END();
}

void loop() {}
```

Run tests:
```bash
platformio test -e lilygo-t-dongle-s3
```

### Serial Debugging

```cpp
// Enable detailed logging
Serial.printf("Heading: %.2f°\n", currentHeading);
Serial.printf("Location: %.6f, %.6f\n", currentLatitude, currentLongitude);
Serial.printf("Distance to location: %.2f km\n", distance);
```

## Troubleshooting Development Issues

### Build Errors

**Error**: "undefined reference to..."
- Solution: Check library is in platformio.ini lib_deps

**Error**: "Cannot find include file..."
- Solution: Verify include path or add to lib_dirs

### Runtime Errors

**Issue**: Magnetometer returns NaN
- Check I2C wiring and pull-ups
- Verify VCC is 3.3V
- Look for I2C address conflicts

**Issue**: GPS never gets fix
- Check antenna connection
- Verify serial wiring (TX/RX swapped?)
- Ensure clear sky view

### Upload Issues

**Error**: "No device found..."
- Check USB cable
- Verify `/dev/ttyUSB*` permissions
- Try `platformio device list`

**Error**: "Timeout waiting for packet header"
- Device may be in boot loop
- Hold GPIO 0 to ground during upload
- Check if USB power is sufficient

## Resources

- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP32-S3 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)
- [HMC5883L Application Note](https://datasheets.maximintegrated.com/en/ds/HMC5883L.pdf)
- [TinyGPS++ Documentation](https://github.com/mikaelkara/TinyGPS-Plus)
- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)

## Contributing

See main README.md for contribution guidelines.
