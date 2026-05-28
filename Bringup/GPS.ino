#include <TinyGPS++.h>
#include <HardwareSerial.h>
#include "System.h"
#include "Credential.h"

HardwareSerial neogps(2);
TinyGPSPlus gps;

// Global variables to hold the latest location
float current_lat = 0.0;
float current_lng = 0.0;

uint32_t gps_tmr = 0;

void setupGPS() {
  neogps.setRxBufferSize(1024);
  neogps.begin(GPS_BAUD, SERIAL_8N1, PIN_UART1_RX, PIN_UART1_TX);
  Serial.println("NEO-8M GPS Initialized");
}

void gpsHandler() {
  // For Debugging
  while (neogps.available() > 0) {
    gps.encode(neogps.read());
  }

  if (millis() - gps_tmr >= 2000) {
    current_lat = STATIC_LAT;
    current_lng = STATIC_LNG;

    Serial.print("Latitude: ");
    Serial.print(STATIC_LAT, 6);
    Serial.print(", Longitude: ");
    Serial.println(STATIC_LNG, 6);

    gps_tmr = millis();
  }
}