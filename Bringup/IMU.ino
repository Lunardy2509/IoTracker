#include "Credential.h"
#include "System.h"
#include <SparkFunMPU9250-DMP.h>

MPU9250_DMP imu;

const int mpu_address = MPU_ADDRESS;

uint8_t dropStatus;
float accelX;
float accelY;
float accelZ;
float roll;
float pitch;
float yaw;

extern void publishIMU(String dropStatus, float roll, float pitch, float yaw);

uint32_t imu_tmr;
uint8_t imu_int_flag;

String dropStatus_string[3] = {"NONE", "FLAT", "TILT"};

float computeMag(float x, float y, float z) {
  float magnitude = sqrt(x * x + y * y + z * z);
  return abs(magnitude);
}

String determineShockStatus() {
  // if (maxNetAccel <= 10.31279056) return "NORMAL";
  // else if (maxNetAccel <= 13.33154273) return "MODERATE";
  // else return "SEVERE";
}

void setupIMU() {
  if (imu.begin() != INV_SUCCESS)
  {
    while (1)
    {
      Serial.println("Unable to communicate with MPU-9250");
      Serial.println("Check connections, and try again.");
      Serial.println();
      delay(5000);
    }
  }

  imu.dmpBegin(DMP_FEATURE_TAP |
              DMP_FEATURE_SEND_RAW_ACCEL |
              DMP_FEATURE_6X_LP_QUAT,
              10);                   // Set DMP rate to 10 Hz

  imu.enableInterrupt();
  imu.setIntLevel(INT_ACTIVE_LOW);
  imu.setIntLatched(INT_LATCHED);

  unsigned short xThresh = 100;   // Set x-axis tap thresh to 100 mg/ms
  unsigned short yThresh = 100;   // Set y-axis tap thresh to 100 mg/ms
  unsigned short zThresh = 100;   // Set z-axis tap thresh to 100 mg/ms
  unsigned char taps = 1;         // Set minimum taps to 1
  unsigned short tapTime = 50;   // Set tap time to 100ms
  unsigned short tapMulti = 100; // Set multi-tap time to 1s
  imu.dmpSetTap(xThresh, yThresh, zThresh, taps, tapTime, tapMulti);
}

void readSensorData() {
  imu.computeEulerAngles();
  roll = imu.roll;
  pitch = imu.pitch;
  yaw = imu.yaw;

  // Serial.println("R/P/Y: " + String(roll) + ", " + String(pitch) + ", " + String(yaw));
}

void imuHandler() {
  dropStatus = 0;
  if (!digitalRead(PIN_IMU_INT)) {
    imu.dmpUpdateFifo();
  }

  if (imu.tapAvailable()) {     
    imu.getTapDir();
    imu.getTapCount();
    
    if ((roll < 45 || roll > 315) && (pitch < 45 || pitch > 315)) {
      dropStatus = 1;
    }
    else {dropStatus = 2;}
    
    Serial.print("Shock: ");
    Serial.println(dropStatus);
  }

  if (millis() - imu_tmr >= 500) {
    readSensorData();

    imu_tmr = millis();
  }
}

inline uint8_t imuDropStatus() {
  return dropStatus;
}

inline String imuDropStatusString() {
  return dropStatus_string[dropStatus];
}