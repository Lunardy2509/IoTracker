#pragma once

// WiFi Credentials
// #define ssid_str                    "IEEE_Accept_IoT"
// #define password_str                "NTUSTIB703lpslab"
#define ssid_str                    "IoTracker"
#define password_str                "12345678"
#define mqttServer_str              "broker.hivemq.com"
#define mqttPort_int                1883

// MQTT Topics
#define mqttTopicContainer_str      "esp32/container_data"
#define mqttTopicIMU_str            "esp32/mpu_data"

// Container Credentials
#define CONTAINER_NUM               "ESP32S"
#define CONTAINER_TYPE              "REEFER"

// OLED Credentials
#define SCREEN_WIDTH                128
#define SCREEN_HEIGHT               64
#define OLED_RESET                  -1
#define SCREEN_ADDRESS              0x3C
#define NUMFLAKES                   10
#define LOGO_HEIGHT                 16
#define LOGO_WIDTH                  16
#define XPOS                        0
#define YPOS                        1
#define DELTAY                      2

// GPS Credentials
#define GPS_BAUD                    9600
#define STATIC_LAT                  25.013453
#define STATIC_LNG                  121.540541

// IMU Credentials
#define MPU_ADDRESS                 0x68
#define MAX_READINGS                5