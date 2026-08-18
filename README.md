# NO-WATCHING

**Useful tool to show where and when your 4th Amendment is getting violated**

A portable compass-based surveillance detection system designed for the LilyGo T-Dongle-S3. This device helps you monitor your location relative to known surveillance infrastructure and alerts you to nearby surveillance zones.

## Features

- **Real-time Digital Compass** - Displays magnetic heading with visual compass rose
- **GPS Tracking** - Receives and processes GPS coordinates for accurate location
- **Surveillance Hotspot Alerts** - Warns when you're near known surveillance locations
- **Distance Calculation** - Shows distance to nearby surveillance infrastructure
- **Portable & Durable** - Runs on LilyGo T-Dongle-S3 microcontroller
- **Low Power** - Designed for extended battery operation

## Hardware Requirements

- **LilyGo T-Dongle-S3** - ESP32-S3 based microcontroller with built-in display
- **HMC5883L Magnetometer** - 3-axis compass sensor (connected via I2C)
- **GPS Module** - NEO-6M or similar (connected via UART1)
- **USB Cable** - For programming and power
- **Micro SD Card** (optional) - For storing surveillance location data

### Wiring Diagram

```
LilyGo T-Dongle-S3:
├── I2C (for magnetometer):
│   ├── GPIO 8 (SDA) → HMC5883L SDA
│   └── GPIO 9 (SCL) → HMC5883L SCL
│
├── UART1 (for GPS):
│   ├── GPIO 16 (RX) → GPS TX
│   └── GPIO 17 (TX) → GPS RX
│
└── Power:
    ├── 3.3V → HMC5883L VCC
    └── GND → HMC5883L GND & GPS GND
```

## Installation & Setup

### Prerequisites

1. **PlatformIO IDE** - Install VS Code and the PlatformIO extension
   ```
   https://platformio.org/
   ```

2. **Python 3.x** - Required by PlatformIO
   ```
   sudo apt install python3 python3-pip
   ```

3. **Git** - Already available in your workspace

### Build Instructions

1. **Install PlatformIO CLI**:
   ```bash
   pip install platformio
   ```

2. **Clone and enter directory**:
   ```bash
   cd /workspaces/NO-WATCHING
   ```

3. **Build the project**:
   ```bash
   platformio run -e lilygo-t-dongle-s3
   ```

4. **Upload to device**:
   ```bash
   platformio run -t upload -e lilygo-t-dongle-s3
   ```

5. **Monitor serial output**:
   ```bash
   platformio device monitor -b 115200
   ```

## Usage

### Initial Startup

1. Power on the device via USB
2. Wait for "Ready!" message on display
3. Ensure GPS module has a satellite fix (typically 30-60 seconds)
4. The compass heading will update in real-time

### Display Information

- **Top section**: Digital compass with cardinal directions (N, E, S, W)
- **Center**: Green needle pointing to magnetic north
- **Bottom**: Current heading in degrees (0-360°)
- **Status line**: Current GPS coordinates and system status
- **Alerts**: Nearby surveillance locations (when within range)

### Surveillance Hotspots

The device comes preloaded with common surveillance locations:

- NYPD Camera Network
- LAPD Surveillance
- Additional locations can be added via SD card

## Software Architecture

### Main Components

```
src/
├── main.cpp          # Main application logic
├── compass.cpp       # Magnetometer driver
└── gps.cpp          # GPS module handler

include/
├── config.h         # Configuration constants
├── compass.h        # Compass sensor definitions
└── gps.h           # GPS definitions

lib/
└── (Third-party libraries installed via platformio.ini)
```

### Key Functions

- `updateCompass()` - Reads magnetometer and calculates heading
- `updateGPS()` - Processes GPS data and updates location
- `calculateDistances()` - Computes distance to surveillance locations
- `displayCompass()` - Renders compass on TFT display
- `displayLocationInfo()` - Shows alerts for nearby surveillance

## Customization

### Adding Surveillance Locations

Edit `src/main.cpp` and modify the `surveillanceLocations` array:

```cpp
SurveillanceLocation surveillanceLocations[] = {
  {40.7128, -74.0060, "Your Location Name", 0},
  {34.0522, -118.2437, "Another Location", 0},
};
```

### Adjusting Magnetic Declination

Update the declination value in `updateCompass()` for your geographic location:

```cpp
float declinationAngle = -0.24; // NYC: -13.9°
```

Find your declination at: https://www.magnetic-declination.com/

### Changing Display Rotation

In `setup()`:
```cpp
tft.setRotation(0); // 0, 1, 2, or 3 for different orientations
```

## Troubleshooting

### Compass not responding
- Check I2C wiring (GPIO 8 & 9)
- Verify sensor is powered (3.3V and GND)
- Serial monitor should show "HMC5883 Magnetometer initialized"

### GPS not getting fix
- Ensure antenna is outside and has clear sky view
- GPS typically takes 30-60 seconds for initial fix
- Check GPS wiring (GPIO 16 & 17)
- Verify baud rate is 9600

### Display issues
- Check TFT display connection
- Verify SPI pins are correct in main.cpp
- Try adjusting display rotation

### Build errors
- Run `platformio run --target clean` then rebuild
- Check Python 3 is installed: `python3 --version`
- Reinstall PlatformIO: `pip install --upgrade platformio`

## Performance Specifications

- **Compass Update Rate**: 10 Hz (100ms)
- **Display Refresh Rate**: 5 Hz (200ms)
- **GPS Update Rate**: Variable (depends on module)
- **Surveillance Check Interval**: 2 Hz (2000ms)
- **Memory Usage**: ~80% of available SRAM
- **Power Consumption**: ~200mA (USB power)

## Legal Notice

This tool is designed for educational and personal privacy awareness purposes only. Users assume all responsibility for:

- Compliance with local, state, and federal laws
- Proper use and operation of GPS and wireless equipment
- Respect for privacy of others
- Any consequences from use of this tool

The developer makes no warranties and is not liable for misuse.

## Contributing

Improvements and bug reports welcome! Please:

1. Test thoroughly on LilyGo T-Dongle-S3
2. Include detailed bug reports
3. Follow existing code style
4. Document new features

## License

MIT License - See LICENSE file for details

## Support

For issues, questions, or suggestions:
- Check the Troubleshooting section
- Review serial monitor output
- Consult the wiring diagram
- Check PlatformIO documentation

---

**Protect your rights. Know your surroundings. Stay aware.** 
