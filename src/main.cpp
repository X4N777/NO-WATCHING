#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_ST7789.h>
#include <Adafruit_GFX.h>
#include <Adafruit_HMC5883_U.h>
#include <Adafruit_Sensor.h>
#include <TinyGPS++.h>
#include "config.h"

// Display setup for LilyGo T-Dongle-S3
#define TFT_CS    5
#define TFT_RST   1
#define TFT_DC    3
#define TFT_MOSI  11
#define TFT_SCLK  12

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);
Adafruit_HMC5883_Unified mag = Adafruit_HMC5883_Unified(12345);

TinyGPSPlus gps;

enum SurveillanceType {
  CAMERA_NETWORK,
  FACIAL_RECOGNITION,
  TRAFFIC_ENFORCEMENT,
  DRONE_ZONE,
  CHECKPOINT,
  CELLTOWER_TRACKER,
  UNKNOWN
};

struct SurveillanceLocation {
  float latitude;
  float longitude;
  String name;
  String description;
  String deviceType;
  SurveillanceType type;
  float range; // Detection range in km
  float distance; // Distance from current location
  bool active; // Is device currently active
};

SurveillanceLocation surveillanceLocations[] = {
  {
    40.7128, -74.0060, 
    "NYPD Lower Manhattan Network", 
    "High-resolution CCTV with facial recognition capabilities. Monitors public intersections and transit hubs.",
    "Axis Communications PTZ Camera",
    CAMERA_NETWORK,
    2.5, 0, true
  },
  {
    34.0522, -118.2437, 
    "LAPD Central Division", 
    "Network of traffic enforcement and public monitoring cameras. Connected to automated license plate readers.",
    "Dahua IPC-HDBW Camera",
    TRAFFIC_ENFORCEMENT,
    3.0, 0, true
  },
  {
    40.7580, -73.9855,
    "Times Square Surveillance Cluster",
    "Dense network of commercial and law enforcement cameras with 24/7 monitoring. Multiple feeds aggregated to central station.",
    "Multiple Sensors - Facial Recognition Enabled",
    FACIAL_RECOGNITION,
    1.5, 0, true
  },
  {
    34.1899, -118.4514,
    "LAX Airport Perimeter",
    "Drone detection radar and thermal imaging system. TSA and airport security integrated monitoring.",
    "Raytheon SkyRanger Radar + FLIR Thermal",
    DRONE_ZONE,
    5.0, 0, true
  },
  {
    40.7489, -73.9680,
    "Grand Central Terminal",
    "CCTV network with behavioral analysis AI. Connected to MTA and NYPD systems for threat detection.",
    "Avigilon AI-Enabled Cameras",
    CHECKPOINT,
    1.2, 0, true
  }
};
const int NUM_LOCATIONS = sizeof(surveillanceLocations) / sizeof(surveillanceLocations[0]);

float currentHeading = 0;
float currentLatitude = 0;
float currentLongitude = 0;

// Function prototypes
void initSensors();
void updateCompass();
void updateGPS();
void calculateDistances();
void displayCompass();
void displayLocationInfo();
void displaySurveillanceAlert(int locationIndex);
String getSurveillanceTypeString(SurveillanceType type);
float calculateDistance(float lat1, float lon1, float lat2, float lon2);
float calculateBearing(float lat1, float lon1, float lat2, float lon2);

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\nNO-WATCHING Compass Initialized");
  Serial.println("4th Amendment Surveillance Detection Tool");
  
  // Initialize display
  tft.init(240, 280);
  tft.setRotation(0);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.println("Initializing...");
  
  // Initialize I2C and sensors
  Wire.begin(8, 9);  // SDA=8, SCL=9 for T-Dongle-S3
  delay(100);
  
  initSensors();
  
  // Setup GPS serial (UART 1)
  Serial.1.begin(9600, SERIAL_8N1, 16, 17);  // RX=16, TX=17
  
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(0, 0);
  tft.println("Ready!");
  delay(2000);
}

void loop() {
  updateCompass();
  updateGPS();
  calculateDistances();
  displayCompass();
  displayLocationInfo();
  delay(100);
}

void initSensors() {
  if (!mag.begin()) {
    Serial.println("ERROR: HMC5883 not detected!");
    tft.fillScreen(ST77XX_BLACK);
    tft.setCursor(0, 0);
    tft.setTextColor(ST77XX_RED);
    tft.println("Sensor Error!");
    while (1);
  }
  Serial.println("HMC5883 Magnetometer initialized");
}

void updateCompass() {
  sensors_event_t event;
  mag.getEvent(&event);
  
  // Calculate heading
  float heading = atan2(event.magnetic.y, event.magnetic.x);
  
  // Adjust for declination (varies by location, using NYC -13.9°)
  float declinationAngle = -0.24;
  heading += declinationAngle;
  
  // Correct for when signs are reversed
  if (heading < 0)
    heading += 2 * PI;
  
  // Convert from radians to degrees
  heading = heading * 180 / PI;
  
  currentHeading = heading;
}

void updateGPS() {
  while (Serial1.available() > 0) {
    char c = Serial1.read();
    gps.encode(c);
  }
  
  if (gps.location.isUpdated()) {
    currentLatitude = gps.location.lat();
    currentLongitude = gps.location.lng();
    Serial.printf("GPS: %.6f, %.6f\n", currentLatitude, currentLongitude);
  }
}

void calculateDistances() {
  if (currentLatitude == 0 && currentLongitude == 0) {
    return; // No GPS fix yet
  }
  
  for (int i = 0; i < NUM_LOCATIONS; i++) {
    surveillanceLocations[i].distance = calculateDistance(
      currentLatitude, currentLongitude,
      surveillanceLocations[i].latitude, surveillanceLocations[i].longitude
    );
  }
}

// Haversine formula to calculate distance between two coordinates
float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
  const float R = 6371; // Earth's radius in km
  float dLat = (lat2 - lat1) * PI / 180;
  float dLon = (lon2 - lon1) * PI / 180;
  float a = sin(dLat / 2) * sin(dLat / 2) +
            cos(lat1 * PI / 180) * cos(lat2 * PI / 180) *
            sin(dLon / 2) * sin(dLon / 2);
  float c = 2 * atan2(sqrt(a), sqrt(1 - a));
  return R * c;
}

float calculateBearing(float lat1, float lon1, float lat2, float lon2) {
  float dLon = (lon2 - lon1) * PI / 180;
  float y = sin(dLon) * cos(lat2 * PI / 180);
  float x = cos(lat1 * PI / 180) * sin(lat2 * PI / 180) -
            sin(lat1 * PI / 180) * cos(lat2 * PI / 180) * cos(dLon);
  float bearing = atan2(y, x) * 180 / PI;
  return fmod(bearing + 360, 360);
}

void displayCompass() {
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate < 200) return; // Update every 200ms
  lastUpdate = millis();
  
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  
  // Draw compass circle
  uint16_t centerX = 120;
  uint16_t centerY = 80;
  uint16_t radius = 50;
  
  tft.drawCircle(centerX, centerY, radius, ST77XX_YELLOW);
  
  // Draw heading indicator
  float rad = currentHeading * PI / 180;
  int16_t endX = centerX + radius * sin(rad);
  int16_t endY = centerY - radius * cos(rad);
  tft.drawLine(centerX, centerY, endX, endY, ST77XX_GREEN);
  
  // Draw cardinal directions
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(centerX - 3, centerY - radius - 10);
  tft.print("N");
  tft.setCursor(centerX + radius + 5, centerY - 3);
  tft.print("E");
  tft.setCursor(centerX - 3, centerY + radius + 5);
  tft.print("S");
  tft.setCursor(centerX - radius - 10, centerY - 3);
  tft.print("W");
  
  // Display heading value
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(40, 150);
  tft.printf("%.1f°", currentHeading);
  
  // Display location info
  tft.setTextSize(1);
  tft.setCursor(0, 170);
  tft.setTextColor(ST77XX_YELLOW);
  if (gps.location.isValid()) {
    tft.printf("Loc: %.4f, %.4f", currentLatitude, currentLongitude);
  } else {
    tft.print("GPS: No Fix");
  }
  
  // Display status
  tft.setCursor(0, 180);
  tft.setTextColor(ST77XX_GREEN);
  tft.print("System: OK");
}

void displayLocationInfo() {
  static unsigned long lastUpdate = 0;
  static int currentAlertIndex = 0;
  
  if (millis() - lastUpdate < 3000) return; // Update every 3 seconds
  lastUpdate = millis();
  
  // Find closest surveillance device within range
  int closestIndex = -1;
  float closestDistance = 100; // Max 100km range for alerts
  
  for (int i = 0; i < NUM_LOCATIONS; i++) {
    if (surveillanceLocations[i].distance < closestDistance && 
        surveillanceLocations[i].distance < surveillanceLocations[i].range) {
      closestDistance = surveillanceLocations[i].distance;
      closestIndex = i;
    }
  }
  
  // Display alert if device is nearby
  if (closestIndex >= 0) {
    displaySurveillanceAlert(closestIndex);
  }
}

void displaySurveillanceAlert(int locationIndex) {
  // Display device information on screen
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(2);
  tft.setCursor(0, 0);
  tft.println("ALERT!");
  
  // Draw alert box
  tft.drawRect(5, 30, 230, 220, ST77XX_RED);
  tft.drawRect(6, 31, 228, 218, ST77XX_RED);
  
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(1);
  tft.setCursor(10, 40);
  tft.print("Surveillance Device Detected");
  
  // Device name
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 55);
  tft.print("Name:");
  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(10, 65);
  String name = surveillanceLocations[locationIndex].name;
  if (name.length() > 24) name = name.substring(0, 24);
  tft.println(name);
  
  // Device type
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 80);
  tft.print("Type:");
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(10, 90);
  tft.println(getSurveillanceTypeString(surveillanceLocations[locationIndex].type));
  
  // Device model
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 105);
  tft.print("Device:");
  tft.setTextColor(ST77XX_MAGENTA);
  tft.setCursor(10, 115);
  String device = surveillanceLocations[locationIndex].deviceType;
  if (device.length() > 26) {
    tft.println(device.substring(0, 26));
    tft.println(device.substring(26));
  } else {
    tft.println(device);
  }
  
  // Distance
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 135);
  tft.print("Distance:");
  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(10, 145);
  tft.printf("%.2f km away\n", surveillanceLocations[locationIndex].distance);
  
  // Description (abbreviated)
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 160);
  tft.print("Info:");
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(1);
  tft.setCursor(10, 170);
  String desc = surveillanceLocations[locationIndex].description;
  if (desc.length() > 26) {
    tft.println(desc.substring(0, 26));
    tft.setCursor(10, 180);
    if (desc.length() > 52) {
      tft.println(desc.substring(26, 52));
    } else {
      tft.println(desc.substring(26));
    }
  } else {
    tft.println(desc);
  }
  
  // Status
  tft.setCursor(10, 210);
  tft.setTextColor(ST77XX_RED);
  if (surveillanceLocations[locationIndex].active) {
    tft.println("STATUS: ACTIVE - AVOID");
  } else {
    tft.println("STATUS: INACTIVE");
  }
  
  // Serial output for detailed logging
  Serial.println("\n============================================");
  Serial.println("*** SURVEILLANCE DEVICE DETECTED ***");
  Serial.printf("Name: %s\n", surveillanceLocations[locationIndex].name.c_str());
  Serial.printf("Type: %s\n", getSurveillanceTypeString(surveillanceLocations[locationIndex].type).c_str());
  Serial.printf("Device: %s\n", surveillanceLocations[locationIndex].deviceType.c_str());
  Serial.printf("Description: %s\n", surveillanceLocations[locationIndex].description.c_str());
  Serial.printf("Distance: %.2f km\n", surveillanceLocations[locationIndex].distance);
  Serial.printf("Location: %.6f, %.6f\n", 
    surveillanceLocations[locationIndex].latitude,
    surveillanceLocations[locationIndex].longitude);
  Serial.printf("Status: %s\n", surveillanceLocations[locationIndex].active ? "ACTIVE" : "INACTIVE");
  Serial.println("============================================\n");
}

String getSurveillanceTypeString(SurveillanceType type) {
  switch (type) {
    case CAMERA_NETWORK:
      return "CCTV Network";
    case FACIAL_RECOGNITION:
      return "Facial Recognition";
    case TRAFFIC_ENFORCEMENT:
      return "Traffic Enforcement";
    case DRONE_ZONE:
      return "Drone Detection";
    case CHECKPOINT:
      return "Security Checkpoint";
    case CELLTOWER_TRACKER:
      return "Cell Tower Tracking";
    default:
      return "Unknown Device";
  }
}
