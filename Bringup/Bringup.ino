#include "System.h"
#include "sin_lut.h"

uint32_t led_tmr = 0;
uint32_t bat_tmr = 0;

void Init_Handler() {
  initOLED();
}

void Startup_Handler() {
  sys.SetStatusLED(0x555555);
  Serial.println("Startup...");
  setupOLED();
  setupWiFi();
  setupBME();
  setupGPS();
  setupIMU();
}

void Shutdown_Handler() {
  Serial.println("Shutdown...");
  shutdownOLED();
}

void Charging_Handler(){
  oledHandler();
  if (sys.IsCharging()) {
    if (led_tmr > 255) {led_tmr = 0;}

    uint8_t y = sinLUT(led_tmr ++);
    sys.SetStatusLED((y << 16) | (y << 8));

    delay(10);
  }
  else {
    sys.SetStatusLED(0x00FF00);
  }
}

void ledHandler() {
  if (imuDropStatus()) {
    switch (imuDropStatus()) {
      case 1: sys.SetStatusLED(0x808000); break;
      case 2: sys.SetStatusLED(0xFF0000); break;
    }
    led_tmr = millis();
  }
  else if (millis() - led_tmr >= 1000) {
    sys.SetStatusLED(0x000000);
    led_tmr = millis();
  }
  else if (millis() - led_tmr >= 900) {
    sys.SetStatusLED(0x00FFFF);
  }
}

void printBatHandler() {
  if (millis() - bat_tmr >= 2000) {
    Serial.println("Battery Voltage: " + String(sys.GetBatteryVoltage()) + " mV");
    bat_tmr = millis();
  }
}

void setup() {
  sys.Init(Init_Handler, Startup_Handler, Shutdown_Handler, Charging_Handler);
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
