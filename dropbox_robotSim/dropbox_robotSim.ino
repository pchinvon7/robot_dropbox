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
  setServo();
  selectAndRunMode();

  

  encoder.setupEncoder();

  encoder.resetEncoders();
  imu.resetAngles();
  
  // 5-1
  fw(30, 30, 0.65, 250, 15, 0);
  fw(30, 30, 0.65, 500, 15, 90);
  fw(30, 30, 0.65, 250, 15, 0);
  fw(30, 30, 0.65, 250, 15, 90);
  fw(30, 30, 0.65, 200, 15, 0);
  setF(1);
  delay(200);
  fw(10, 10, 0.65, 300, 30, 0);
  delay(200);
  // 1-8
  bw(30, 30, 0.8, 250, 15, 0);
  bw(30, 30, 0.8, 300, 15, 90);
  bw(30, 30, 0.8, 300, 15, 0);
  bw(30, 30, 0.8, 300, 15, -90);
  bw(30, 30, 0.8, 200, 15, 0);
  setB(1);
  delay(200);
  bw(10, 10, 0.65, 400, 30, 0);
  delay(200);
  // 8-3
  fw(30, 30, 0.65, 200, 15, 0);
  fw(30, 35, 0.65, 730, 15, -90);
  fw(30, 30, 0.65, 280, 15, 0);
  fw(30, 30, 0.65, 300, 15, 90);
  fw(30, 30, 0.65, 200, 15, 0);
  setF(1);
  delay(200);
  fw(10, 10, 0.65, 200, 30, 0);
  dropF();
  delay(200);
  // 3-7
  bw(30, 30, 0.8, 200, 15, 0);
  bw(30, 30, 0.8, 300, 15, 90);
  bw(30, 30, 0.8, 300, 15, 0);
  bw(30, 30, 0.8, 550, 15, -90);
  bw(30, 30, 0.8, 200, 15, 0);
  setB(1);
  delay(200);
  bw(10, 10, 0.65, 200, 30, 0);
  dropB();
  delay(200);
  // 7-4
  fw(30, 30, 0.65, 200, 15, 0);
  fw(30, 30, 0.65, 500, 15, -90);
  fw(30, 30, 0.65, 300, 15, 0);
  setF(1);
  delay(200);
  fw(10, 10, 0.65, 200, 30, 0);
  dropF();
  delay(200);
  // 4-6
  bw(30, 30, 0.8, 500, 15, 0);
  bw(30, 30, 0.8, 300, 15, -90);
  bw(30, 30, 0.8, 200, 15, 0);
  setB(1);
  delay(200);
  bw(10, 10, 0.8, 200, 30, 0);
  dropB();
  delay(200);
  // 6-2
  fw(30, 30, 0.65, 200, 15, 0);
  fw(30, 30, 0.65, 300, 15, 90);
  fw(30, 30, 0.65, 300, 15, 0);
  setF(1);
  delay(200);
  fw(10, 10, 0.65, 500, 30, 0);




}

void loop() {
  imu.update();
  Serial.println(imu.yaw());
  delay(50);

}
