#include <BME280I2C.h>

BME280I2C bme;

// Global variables to hold the latest readings
float current_temp = 0.0;
float current_hum = 0.0;
float current_pres = 0.0;

void setupBME() {

  while (!bme.begin()) {
    Serial.println("Could not find BME280 Sensor!");
    delay(1000);
  }

  switch (bme.chipModel()) {
    case BME280::ChipModel_BME280:
      Serial.println("Found BME280 sensor! Success.");
      break;
    case BME280::ChipModel_BMP280:
      Serial.println("Found BMP280 sensor! No Humidity available.");
      break;
    default:
      Serial.println("Found UNKNOWN sensor! Error!");
  }
}

void printBME280Data(Stream* client) {
  float temp(NAN), hum(NAN), pres(NAN);
  BME280::TempUnit tempUnit(BME280::TempUnit_Celsius);
  BME280::PresUnit presUnit(BME280::PresUnit_Pa);
  bme.read(pres, temp, hum, tempUnit, presUnit);
  client->print("Temp: ");
  client->print(temp);
  client->print("°" + String(tempUnit == BME280::TempUnit_Celsius ? 'C' : 'F'));
  client->print("\t\tHumidity: ");
  client->print(hum);
  client->print("% RH");
  client->print("\t\tPressure: ");
  client->print(pres);
  client->println("Pa");
}

void bmeHandler() {
  static uint32_t prev_bme_ms = 0;

  if (millis() - prev_bme_ms >= 2000) {
    prev_bme_ms = millis();

    BME280::TempUnit tempUnit(BME280::TempUnit_Celsius);
    BME280::PresUnit presUnit(BME280::PresUnit_Pa);

    // Read directly into our global variables
    bme.read(current_pres, current_temp, current_hum, tempUnit, presUnit);

    Serial.print("Temperature: ");
    Serial.print(current_temp);
    Serial.println(" °C");
    Serial.print("Humidity: ");
    Serial.print(current_hum);
    Serial.println("%");
    Serial.print("Pressure: ");
    Serial.print(current_pres / 1000.0);
    Serial.println(" Pa");
  }
}