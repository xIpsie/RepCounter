#include "LSM6DS3.h"
#include "Wire.h"

LSM6DS3 myIMU(I2C_MODE, 0x6A);
bool atTop = false;
int reps = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial);
  myIMU.begin();
}

void loop() {
  float x = myIMU.readFloatAccelX();
  float y = myIMU.readFloatAccelY();
  float z = myIMU.readFloatAccelZ();

  if (!atTop && y < -0.5) {
    atTop = true;
    reps++;
  } else if (y > 0.3 && atTop) {
    atTop = false;
  }

  Serial.print("x:");     Serial.print(x);
  Serial.print(",y:");    Serial.print(y);
  Serial.print(",z:");    Serial.print(z);
  Serial.print(",reps:"); Serial.println(reps);

  delay(20);
}
