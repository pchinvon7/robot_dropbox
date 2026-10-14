// void setServo()
//   {
//     robot.setservo(0, setServoF);
//     robot.setservo(1, setServoB);
//   }
// void dropF()
//   {
//     robot.setservo(0, setServoF - 150);
//     delay(300);
//     robot.setservo(0, setServoF);
//   }
// void dropB()
//   {
//     robot.setservo(1, setServoB - 150);
//     delay(300);
//     robot.setservo(1, setServoB);
//   }




void setServo()
  {
    robot.setservo(1, setServoF);
    robot.setservo(0, setServoB);
  }
void dropF()
  {
    robot.setservo(1, setServoF - 130);
    delay(300);
    robot.setservo(1, setServoF);
  }
void dropB()
  {
    robot.setservo(0, setServoB - 130);
    delay(300);
    robot.setservo(0, setServoB);
  }