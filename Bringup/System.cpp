#include <Arduino.h>
#include "System.h"
#include <Ticker.h>
#include <Wire.h>

System_t sys;
Ticker timer1;

volatile uint8_t ticks100ms;
volatile uint8_t pwrButtonCounter;
volatile uint8_t pwrButtonState;
volatile uint16_t vbatRawData;
uint8_t pwrButtonLastState;
volatile SystemState_t systemState;

void Timer500ms_InterruptHandler() {
  vbatRawData += analogRead(PIN_BAT_VSENSE);
  vbatRawData /= 2;
}

void Timer100ms_InterruptHandler() {
  ticks100ms ++;

  if (ticks100ms % 5 == 0) {Timer500ms_InterruptHandler();}
  
  if (!digitalRead(PIN_PWR_BTN)) {
    pwrButtonCounter ++;
    if (pwrButtonCounter > 20) {
      pwrButtonState = 2;
      pwrButtonCounter = 0;
    }
  }
  else if (pwrButtonCounter >= 2 && pwrButtonCounter <= 20) {
    pwrButtonState = 1;
    pwrButtonCounter = 0;
  }
  else {
    pwrButtonCounter = 0;
  }

  if (pwrButtonState == 2) {
    if (systemState == ON) {sys.Poweroff();}
  }
}

SystemState_t System_t::GetState() {
  return systemState;
}

void System_t::Init(void (*InitCallback)(), void (*StartupCallback)(), void (*ShutdownCallback)(), void (*ChargingCallback)()) {
  // Register callbacks
  init_CallbackHandler = InitCallback;
  startup_CallbackHandler = StartupCallback;
  shutdown_CallbackHandler = ShutdownCallback;
  charging_CallbackHandler = ChargingCallback;

  systemState = OFF;

  // Set directions
  pinMode(PIN_PGOOD_N   , INPUT);
  pinMode(PIN_SYS_EN    , OUTPUT);
  pinMode(PIN_PWR_BTN   , INPUT);
  pinMode(PIN_BAT_VSENSE, INPUT);
  pinMode(PIN_SPI2_CS_N , OUTPUT);
  pinMode(SPI2_MOSI     , OUTPUT);
  pinMode(SPI2_CLK      , OUTPUT);
  pinMode(SPI2_MISO     , INPUT);
  pinMode(PIN_IO1       , OUTPUT);
  pinMode(PIN_IO2       , OUTPUT);
  pinMode(PIN_IO3       , OUTPUT);
  pinMode(PIN_IMU_INT   , INPUT);
  pinMode(PIN_CHG_N     , INPUT);
  pinMode(PIN_CHG_EN_N  , OUTPUT);
  pinMode(PIN_LED_B     , OUTPUT);
  pinMode(PIN_LED_G     , OUTPUT);
  pinMode(PIN_LED_R     , OUTPUT);
  pinMode(PIN_UART1_TX  , OUTPUT);
  pinMode(PIN_UART1_RX  , INPUT_PULLUP);
  
  // Set states
  digitalWrite(PIN_SYS_EN    , HIGH);
  digitalWrite(PIN_SPI2_CS_N , HIGH);
  digitalWrite(SPI2_MOSI     , LOW);
  digitalWrite(SPI2_CLK      , LOW);
  digitalWrite(PIN_IO1       , LOW);
  digitalWrite(PIN_IO2       , LOW);
  digitalWrite(PIN_IO3       , LOW);
  digitalWrite(PIN_CHG_EN_N  , LOW);
  digitalWrite(PIN_UART1_TX  , HIGH);
  digitalWrite(PIN_LED_R     , HIGH);
  digitalWrite(PIN_LED_G     , HIGH);
  digitalWrite(PIN_LED_B     , HIGH);
  sys.SetStatusLED(0x000000);

  delay(100);
  vbatRawData = analogRead(PIN_BAT_VSENSE);

  // Peripherals
  Serial.begin(115200);
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  // Timer
  timer1.attach(0.1, Timer100ms_InterruptHandler);

  init_CallbackHandler();

  digitalWrite(PIN_SYS_EN    , LOW);

  // Startup catch
#ifndef PWR_BTN_BYPASS
  while (pwrButtonState != 2) {
    if (IsPowerConnected()) {
      systemState = CHG;
      charging_CallbackHandler();
    }
    else {
      sys.SetStatusLED(0x000000);
    }
  }
  sys.SetStatusLED(0x000000);
#endif

  pwrButtonState = 0;
  digitalWrite(PIN_SYS_EN    , HIGH);

  startup_CallbackHandler();
  pwrButtonState = 0;
  systemState = ON;
}

void System_t::Handler() {
  while (systemState != ON);
  if (pwrButtonState != pwrButtonLastState) {
    pwrButtonLastState = pwrButtonState;
  }
  else {
    pwrButtonState = 0;
    pwrButtonLastState = 0;
  }
}

void System_t::Poweroff() {
  systemState = OFF;
  shutdown_CallbackHandler();
  delay(50);
  digitalWrite(PIN_IO1       , LOW);
  digitalWrite(PIN_IO2       , LOW);
  digitalWrite(PIN_IO3       , LOW);
  digitalWrite(PIN_CHG_EN_N  , LOW);
  SetStatusLED(0x000000);
  delay(50);
  digitalWrite(PIN_SYS_EN, LOW);
  while (!digitalRead(PIN_PWR_BTN));
  delay(50);
  Reset();
}

void System_t::Reset() {
  ESP.restart();
  while(1);
}

uint16_t System_t::GetBatteryVoltage() {
  // ADC readings * 0.8058 / 0.5494
  return vbatRawData * 1.5352 + (IsPowerConnected() ? -180 : 50);
}

uint8_t System_t::GetBatteryPercentage() {
  // 0-100% = 3700-4200mV
  uint16_t vbat = GetBatteryVoltage();
  vbat = (vbat < 4200 ? (vbat > 3700 ? vbat : 3700) : 4200);
  return (vbat - 3700) / 5;
}

uint8_t System_t::GetPowerButtonState() {
  return pwrButtonState;
}
uint8_t System_t::IsCharging() {
  return (!digitalRead(PIN_CHG_N)) & (!digitalRead(PIN_PGOOD_N));
}
uint8_t System_t::IsPowerConnected() {
  return !digitalRead(PIN_PGOOD_N);
}

void System_t::SetStatusLED(uint32_t RGB) {
  analogWrite(PIN_LED_R, 0xFF - ((RGB >> 16) & 0xFF));
  analogWrite(PIN_LED_G, 0xFF - ((RGB >> 8) & 0xFF));
  analogWrite(PIN_LED_B, 0xFF - ((RGB) & 0xFF));
}
