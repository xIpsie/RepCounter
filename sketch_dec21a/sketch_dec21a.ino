#include "LSM6DS3.h"
#include "Wire.h"
#include <ArduinoBLE.h>

LSM6DS3 myIMU(I2C_MODE, 0x6A);
BLEService repService("19B10000-E8F2-537E-4F6C-D104768A1214");
BLEIntCharacteristic repChar("19B10001-E8F2-537E-4F6C-D104768A1214", BLERead | BLENotify);

bool atTop = false;
int reps = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial);
  myIMU.begin();
  BLE.begin();
  BLE.setLocalName("RepCounter");
  BLE.setAdvertisedService(repService);
  repService.addCharacteristic(repChar);
  BLE.addService(repService);
  repChar.writeValue(0);
  BLE.advertise();
}

void loop() {
  BLE.poll();
  float x = myIMU.readFloatAccelX();
  float y = myIMU.readFloatAccelY();
  float z = myIMU.readFloatAccelZ();

  if (!atTop && y < -0.5) {
    atTop = true;
    reps++;
    repChar.writeValue(reps);
  } else if (y > 0.3 && atTop) {
    atTop = false;
  }

  Serial.print("x:");     Serial.print(x);
  Serial.print(",y:");    Serial.print(y);
  Serial.print(",z:");    Serial.print(z);
  Serial.print(",reps:"); Serial.println(reps);

  delay(20);
}
