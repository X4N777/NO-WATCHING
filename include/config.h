#ifndef CONFIG_H
#define CONFIG_H

// Display Configuration
#define DISPLAY_WIDTH 240
#define DISPLAY_HEIGHT 280
#define TFT_ROTATION 0

// I2C Configuration
#define I2C_SDA 8
#define I2C_SCL 9

// GPS Configuration
#define GPS_RX 16
#define GPS_TX 17
#define GPS_BAUD 9600

// Sensor Configuration
#define COMPASS_UPDATE_INTERVAL 100  // ms
#define DISPLAY_UPDATE_INTERVAL 200  // ms
#define LOCATION_CHECK_INTERVAL 2000 // ms

// Compass Declination (in radians)
// For New York City: -13.9 degrees
#define MAGNETIC_DECLINATION -0.24

// Application Configuration
#define APP_NAME "NO-WATCHING"
#define APP_VERSION "1.0.0"
#define APP_DESC "4th Amendment Surveillance Detection Tool"

#endif // CONFIG_H
