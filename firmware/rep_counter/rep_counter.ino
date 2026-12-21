#include "LSM6DS3.h"
#include "Wire.h"
#include <ArduinoBLE.h>
#include "profiles.h"

LSM6DS3 myIMU(I2C_MODE, 0x6A);
BLEService repService("19B10000-E8F2-537E-4F6C-D104768A1214");
BLEIntCharacteristic repChar("19B10001-E8F2-537E-4F6C-D104768A1214", BLERead | BLENotify);
BLEByteCharacteristic cmdChar("19B10002-E8F2-537E-4F6C-D104768A1214", BLEWrite);

bool atTop = false;
int reps = 0;

void setup() {
  Serial.begin(115200);
  myIMU.begin();
  BLE.begin();
  BLE.setLocalName("RepCounter");
  BLE.setAdvertisedService(repService);
  repService.addCharacteristic(repChar);
  repService.addCharacteristic(cmdChar);
  BLE.addService(repService);
  repChar.writeValue(0);
  BLE.advertise();
}

void loop() {
  BLE.poll();

  if (cmdChar.written()) {
    if (cmdChar.value() == 1) {
      reps = 0;
      repChar.writeValue(reps);
    }
  }

  float x = myIMU.readFloatAccelX();
  float y = myIMU.readFloatAccelY();
  float z = myIMU.readFloatAccelZ();

  float acc[3] = {x, y, z};
  float v = acc[curl.axis]; 

  if (!atTop && v < curl.countAt) {
    atTop = true;
    reps++;
    repChar.writeValue(reps);
  } else if (atTop && v > curl.resetAt) {
    atTop = false;
  }

  Serial.print("x:");     Serial.print(x);
  Serial.print(",y:");    Serial.print(y);
  Serial.print(",z:");    Serial.print(z);
  Serial.print(",reps:"); Serial.println(reps);

  delay(20);
}