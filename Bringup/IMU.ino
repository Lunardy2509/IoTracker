#include "Credential.h"
#include <SparkFunMPU9250-DMP.h>

MPU9250_DMP imu;

const int mpu_address = MPU_ADDRESS;

// // Accel Buffers
// float accelXBuffer[MAX_READINGS];
// float accelYBuffer[MAX_READINGS];
// float accelZBuffer[MAX_READINGS];

// // Gyro Buffers
// float gyroXBuffer[MAX_READINGS];
// float gyroYBuffer[MAX_READINGS];
// float gyroZBuffer[MAX_READINGS];

float accelX = imu.calcAccel(imu.ax);
float accelY = imu.calcAccel(imu.ay);
float accelZ = imu.calcAccel(imu.az);

float gyroX = imu.calcGyro(imu.gx);
float gyroY = imu.calcGyro(imu.gy);
float gyroZ = imu.calcGyro(imu.gz);

float roll = imu.roll
float pitch = imu.pitch
float yaw = imu.yaw

// float netAccelReadings[MAX_READINGS];
// int imuIndex = 0;
// bool bufferFull = false;

extern void publishIMU(String shockStatus, float avgX, float avgY, float avgZ, float avgGyroX, float avgGyroY, float avgGyroZ);

String current_shockStatus = "NORMAL";

float computeNetAccel(float x, float y, float z) {
  float magnitude = sqrt(x * x + y * y + z * z);
  return abs(magnitude - 9.81);
}

// float getMaxNetAccel() {
//   float maxVal = netAccelReadings[0];
//   int limit = bufferFull ? MAX_READINGS : imuIndex;

//   for (int i = 1; i < limit; i++) {
//     if (netAccelReadings[i] > maxVal) {
//       maxVal = netAccelReadings[i];
//     }
//   }
//   return maxVal;
// }

// float computeAverage(float* dataArray) {
//   int limit = bufferFull ? MAX_READINGS : imuIndex;
//   if (limit == 0) return 0.0;

//   float sum = 0;
//   for (int i = 0; i < limit; i++) {
//     sum += dataArray[i];
//   }
//   return sum / limit;
// }

String determineShockStatus(float maxNetAccel) {
  if (maxNetAccel <= 10.31279056) return "NORMAL";
  else if (maxNetAccel <= 13.33154273) return "MODERATE";
  else return "SEVERE";
}

void setupIMU() {
  if (imu.begin() != INV_SUCCESS)
  {
    while (1)
    {
      SerialPort.println("Unable to communicate with MPU-9250");
      SerialPort.println("Check connections, and try again.");
      SerialPort.println();
      delay(5000);
    }
  }

  imu.dmpBegin(DMP_FEATURE_TAP |
              DMP_FEATURE_SEND_RAW_ACCEL |
              DMP_FEATURE_6X_LP_QUAT,
              10);                   // Set DMP rate to 10 Hz
}

void readSensorData() {
  
}

// void readSensorData() {
//   Wire.beginTransmission(mpu_address);
//   Wire.write(0x3B);  // 0x3B is the starting register for Accel X
//   Wire.endTransmission(false);
//   Wire.requestFrom(mpu_address, 14, true);

//   // Read Accel bytes
//   int16_t accelX = Wire.read() << 8 | Wire.read();
//   int16_t accelY = Wire.read() << 8 | Wire.read();
//   int16_t accelZ = Wire.read() << 8 | Wire.read();

//   // Read Temp bytes (we just read them to clear the buffer)
//   int16_t tempRaw = Wire.read() << 8 | Wire.read();

//   // Read Gyro bytes
//   int16_t gyroX = Wire.read() << 8 | Wire.read();
//   int16_t gyroY = Wire.read() << 8 | Wire.read();
//   int16_t gyroZ = Wire.read() << 8 | Wire.read();

//   // Clear the rest of the buffer (Temp and Gyro) to keep I2C bus happy
//   for (int i = 0; i < 8; i++) Wire.read();

//   // Convert RAW LSB to m/s^2 (Assuming +/- 2g scale: 16384 LSB/g)
//   float ax_ms2 = (accelX / 16384.0) * 9.81;
//   float ay_ms2 = (accelY / 16384.0) * 9.81;
//   float az_ms2 = (accelZ / 16384.0) * 9.81;

//   // Convert Gyro RAW LSB to Degrees Per Second (Assuming +/- 250 dps scale: 131 LSB/dps)
//   float gx_dps = (gyroX / 131.0);
//   float gy_dps = (gyroY / 131.0);
//   float gz_dps = (gyroZ / 131.0);

//   float netAccel = computeNetAccel(ax_ms2, ay_ms2, az_ms2);

//   // Buffer all the data
//   accelXBuffer[imuIndex] = ax_ms2;
//   accelYBuffer[imuIndex] = ay_ms2;
//   accelZBuffer[imuIndex] = az_ms2;

//   gyroXBuffer[imuIndex] = gx_dps;
//   gyroYBuffer[imuIndex] = gy_dps;
//   gyroZBuffer[imuIndex] = gz_dps;

//   netAccelReadings[imuIndex] = netAccel;
//   imuIndex++;

//   if (imuIndex >= MAX_READINGS) {
//     imuIndex = 0;  // Reset index
//     bufferFull = true;

//     // Calculate Accel Averages
//     float maxNet = getMaxNetAccel();
//     float avgAccX = computeAverage(accelXBuffer);
//     float avgAccY = computeAverage(accelYBuffer);
//     float avgAccZ = computeAverage(accelZBuffer);
    
//     // Calculate Gyro Averages
//     float avgGyroX = computeAverage(gyroXBuffer);
//     float avgGyroY = computeAverage(gyroYBuffer);
//     float avgGyroZ = computeAverage(gyroZBuffer);

//     String shockStatus = determineShockStatus(maxNet);
//     current_shockStatus = shockStatus;

//     publishIMU(shockStatus, avgAccX, avgAccY, avgAccZ, avgGyroX, avgGyroY, avgGyroZ);
//   }
// }

void imuHandler() {
  static uint32_t prev_ms = 0;
  if (millis() - prev_ms >= 2000) {
    prev_ms = millis();
    readSensorData();

    Serial.print("SHOCK Status: ");
    Serial.println(current_shockStatus);
  }
}