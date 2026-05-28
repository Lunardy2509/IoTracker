#pragma once

#define PIN_PGOOD_N     4
#define PIN_SYS_EN      5
#define PIN_PWR_BTN     6
#define PIN_BAT_VSENSE  7
#define PIN_I2C_SDA     8
#define PIN_I2C_SCL     9
#define PIN_SPI2_CS_N   10
#define SPI2_MOSI       11
#define SPI2_CLK        12
#define SPI2_MISO       13
#define PIN_IO1         14
#define PIN_IO2         15
#define PIN_IO3         16
#define PIN_CHG_N       17
#define PIN_CHG_EN_N    18
#define PIN_IMU_INT     38
#define PIN_LED_B       48
#define PIN_LED_G       47
#define PIN_LED_R       21
#define PIN_UART1_TX    39
#define PIN_UART1_RX    40

// #define PWR_BTN_BYPASS  1

enum SystemState_t {
  OFF,
  ON,
  CHG
};

struct System_t {
  public:
    void Init(void (*InitCallback)(), void (*StartupCallback)(), void (*ShutdownCallback)(), void (*ChargingCallback)());
    void Handler();
    void Poweroff();
    void Reset();
    void SetStatusLED(uint32_t RGB);
    uint16_t GetBatteryVoltage();
    uint8_t GetBatteryPercentage();
    uint8_t GetPowerButtonState();
    uint8_t IsCharging();
    uint8_t IsPowerConnected();
    SystemState_t GetState();

  private:
    void (*init_CallbackHandler)();
    void (*startup_CallbackHandler)();
    void (*shutdown_CallbackHandler)();
    void (*charging_CallbackHandler)();
};

extern System_t sys;