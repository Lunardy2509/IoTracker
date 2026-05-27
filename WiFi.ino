#include <WiFi.h>
#include <PubSubClient.h>
#include "System.h"
#include "Credential.h"

// WiFi and MQTT Configuration
const char* ssid = ssid_str;
const char* password = password_str;
const char* mqttServer = mqttServer_str;
const int mqttPort = mqttPort_int;

const char* mqttTopicContainer = mqttTopicContainer_str;
const char* mqttTopicIMU = mqttTopicIMU_str;

extern float current_temp;
extern float current_hum;
extern float current_pres;
extern float current_lat;
extern float current_lng;

// Networking Utilities
WiFiClient espClient;
PubSubClient client(espClient);

void setupWiFi() {
  Serial.println("WiFi connetion begin...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(".");
  }
  Serial.println("\nWiFi Connected!");

  setupMQTT();
}

void setupMQTT() {
  client.setServer(mqttServer, mqttPort);
}

void reconnectMQTT() {
  while (!client.connected()) {
    Serial.println("Attempting MQTT Connection...");
    String clientId = "IoTracker-" + String(random(0, 10000));
    if (client.connect(clientId.c_str())) {
      Serial.println(" Connected!");
    } else {
      delay(5000);
    }
  }
}

void publishContainer() {
  static uint32_t last_container_ms = 0;

  if (millis() - last_container_ms >= 5000) {  // 60,000 ms = 1 minute
    last_container_ms = millis();
    if (!client.connected()) return;

    String payload = "{";
    payload += "\"container_number\": \"" + String(CONTAINER_NUM) + "\", ";
    payload += "\"container_type\": \"" + String(CONTAINER_TYPE) + "\", ";
    payload += "\"temperature\": " + String(current_temp, 2) + ", ";
    payload += "\"humidity\": " + String(current_hum, 2) + ", ";
    payload += "\"pressure\": " + String(current_pres / 1000.0, 2) + ", ";
    payload += "\"latitude\": " + String(current_lat, 6) + ", ";
    payload += "\"longitude\": " + String(current_lng, 6);
    payload += "}";

    Serial.println("Publishing Container Data: " + payload);
    client.publish(mqttTopicContainer, payload.c_str());
  }
}

// Inject every 1 minute
void publishIMU(String shockStatus, float avgAccX, float avgAccY, float avgAccZ, float avgGyroX, float avgGyroY, float avgGyroZ) {
  if (!client.connected()) return;

  String payload = "{";
  payload += "\"container_number\": \"" + String(CONTAINER_NUM) + "\", ";
  payload += "\"shock_status\": \"" + shockStatus + "\", ";
  payload += "\"avg_accel_x\": " + String(avgAccX, 2) + ", ";
  payload += "\"avg_accel_y\": " + String(avgAccY, 2) + ", ";
  payload += "\"avg_accel_z\": " + String(avgAccZ, 2) + ", ";
  payload += "\"avg_gyro_x\": " + String(avgGyroX, 2) + ", ";
  payload += "\"avg_gyro_y\": " + String(avgGyroY, 2) + ", ";
  payload += "\"avg_gyro_z\": " + String(avgGyroZ, 2);
  payload += "}";

  Serial.println("Publishing IMU Data: " + payload);
  client.publish(mqttTopicIMU, payload.c_str());
}

void mqttHandler() {
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();

  publishContainer();
}