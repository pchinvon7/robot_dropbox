#include <PiperPico2.h>
#include <Wire.h>
#include "BNO055.h"
#include <EncoderLibrarys.h>

EncoderLibrarys encoder(20, 19, 22, 21);
BNO055 imu;
PiperPico2 robot;

int lastDegree = 0;
int fb;
int LR;

int setServoF = 180;
int setServoB = 180;

void setup() {
  opt_begin();
  selectAndRunMode();

  encoder.setupEncoder();

  encoder.resetEncoders();
  imu.resetAngles();

  travel(1, 3, 'f');
  // fastRotate(90, 70, 0.6);
  // fw(30, 30, 15, 2, 100, 90, 0);
  // fastRotate(180, 30, 1.4);
  // setF(1);
  // fw(30, 30, 15, 2, 50, 180, 30);
  // setF(1);
  // fw(10, 30, 15, 0.6, 250, 0, 0);
  // fw(10, 30, 15, 0.6, 250, -90, 0);
  //setF(1);



}

void loop() {
  imu.update();
  Serial.println(imu.yaw());
  delay(50);

}
