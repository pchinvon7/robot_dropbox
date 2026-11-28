// แท็บหลัก: เริ่มบอร์ดและเขียนโปรแกรมหุ่นยนต์ที่นี่
// ตั้งค่าฮาร์ดแวร์ใน set_bord และดูตัวอย่างคำสั่งใน README
#include <PiperPico2.h>
// #include <Wire.h>
// #include "BNO055.h"

PiperPico2 robot;
// BNO055 imu;
bool boardReady = false;

bool set_bord();
void ui_begin();
bool ui_update();
bool readGyro(float& yawDegrees, float& zDegreesPerSecond);
bool resetGyroYaw();
bool readGyroYaw(float& yawDegrees);
float yaw;

int lastDegree = 0;
int fb = 0;

void setup() {
  Serial.begin(115200);
  boardReady = set_bord();
  if (!boardReady) {
    Serial.println("Board initialization failed; motor commands disabled in this sketch.");
    return;
  }
  Serial.println("PiperPico2 ready. See README and set_bord tabs.");

  // รอในเมนูจนกดสั้นเลือก RUN: บิ๊ปยาว แล้วออกจากลูปเมนู
  while (!ui_update()) delay(1);
  resetGyroYaw();
  // เขียนโปรแกรมหุ่นยนต์ที่ทำครั้งเดียวไว้ตรงนี้ เริ่มทันทีหลังเสียง RUN จบ


  // robot.motor('A', 60);
  // robot.motor('C', 60);

      fw(80, 80, 1.2, 200, 0, 0);
      fw(80, 80, 1.2, 300, 0, 90);
      fw(80, 80, 1.2, 300, 0, 0);

      Sfw(50, 50, 1.2, 50, 0);
      
      delay(500);

      bw(80, 80, 1.2, 200, 0, 0);
      bw(80, 80, 1.2, 500, 0, -90);
      bw(80, 80, 1.2, 300, 0, 0);
      bw(80, 80, 1.2, 300, 0, 90);
      bw(80, 80, 1.2, 200, 0, 0);

  




  if (!robot.motorOK()) {
    Serial.println("Motor C command failed. Check PCA9685/I2C.");
  }
}

void loop() {
  // if (boardReady && readGyroYaw(yaw)) {
  //   Serial.println(yaw);
  // }
  // Serial.println(robot.adcRead(8));
  delay(30);
}
