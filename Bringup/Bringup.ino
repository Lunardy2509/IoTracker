#include "System.h"
#include <Wire.h>

void Startup_Handler() {
  Serial.println("Startup...");
}

void Shutdown_Handler() {
  Serial.println("Shutdown...");
  shutdownOLED();
}

void Charging_Handler(){
  sys.SetStatusLED(0xFFFF00);
  delay(250);
  sys.SetStatusLED(0x000000);
  delay(250);
}

void ledHandler() {
  static uint32_t prev_ms = 0;
  static uint8_t led_step = 0;

  if (millis() - prev_ms >= 500) {
    prev_ms = millis();
    switch (led_step) {
      case 0: sys.SetStatusLED(0x00FFFF); break;
      case 1: sys.SetStatusLED(0x000000); break;
    }
    led_step = (led_step + 1) % 2;
  }
}

void printBatHandler() {
  static uint32_t prev_bat_ms = 0;
  if (millis() - prev_bat_ms >= 2000) {
    prev_bat_ms = millis();
    Serial.println("Battery Voltage: " + String(sys.GetBatteryVoltage()) + " mV");
  }
}

void setup() {
  sys.Init(Startup_Handler, Shutdown_Handler, Charging_Handler);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  setupWiFi();
  setupIMU();
  setupBME();
  setupGPS();
  setupOLED();
}

void loop() {
  sys.Handler();
  ledHandler();
  mqttHandler();
  imuHandler();
  bmeHandler();
  gpsHandler();
  oledHandler();
  printBatHandler();
}
