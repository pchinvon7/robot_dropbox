void setF(int times)
  {
    int timess = 0;
    while(timess < times)
      {
        if(robot.adcRead(1) > robot.adcMD(1) && robot.adcRead(7) > robot.adcMD(7))
          {
            do{Motor(10, 10);}while(robot.adcRead(1) > robot.adcMD(1) && robot.adcRead(7) > robot.adcMD(7));
            Motor(-10, -10);
            delay(10);
            Motor(1, 1);
          }
        
        if(robot.adcRead(1) < robot.adcMD(1) && robot.adcRead(7) > robot.adcMD(7))
          {
            do{Motor(-20, 30);}while(robot.adcRead(7) > robot.adcMD(7));
            Motor(20, -20);
            delay(10);
            Motor(1, 1);

          }
        else if(robot.adcRead(7) < robot.adcMD(7) && robot.adcRead(1) > robot.adcMD(1))
          {
            do{Motor(30, -20);}while(robot.adcRead(1) > robot.adcMD(1));
            Motor(-20, 20);
            delay(10);
            Motor(1, 1);
          }
        if(times > 1)
          {
            Motor(-10, -10);
            delay(100);
            Motor(20, 20);
            delay(10);
            Motor(1, 1);
          }
        timess = timess + 1;
      }
    if(times > 1)
      {
        do{Motor(20, 20);}while(robot.adcRead(1) > robot.adcMD(1) || robot.adcRead(7) > robot.adcMD(7));
        Motor(-10, -10);
        delay(50);
        Motor(1, 1);
      }
    Motor(-20, -20);
    delay(40);
    Motor(1, 1);
  }
void setB(int times)
  {
    int timess = 0;
    while(timess < times)
      {
        if(robot.adcRead(0) > robot.adcMD(0) && robot.adcRead(8) > robot.adcMD(8))
          {
            do{Motor(-10, -10);}while(robot.adcRead(0) > robot.adcMD(0) && robot.adcRead(8) > robot.adcMD(8));
            Motor(20, 20);
            delay(10);
            Motor(1, 1);
          }
        
        if(robot.adcRead(0) < robot.adcMD(0) && robot.adcRead(8) > robot.adcMD(8))
          {
            do{Motor(10, -50);}while(robot.adcRead(8) > robot.adcMD(8));
            Motor(1, 10);
            delay(10);
            Motor(1, 1);

          }
        else if(robot.adcRead(8) < robot.adcMD(8) && robot.adcRead(0) > robot.adcMD(0))
          {
            do{Motor(-50, 10);}while(robot.adcRead(0) > robot.adcMD(0));
            Motor(10, 1);
            delay(10);
            Motor(1, 1);
          }
        if(times > 1)
          {
            Motor(20, 20);
            delay(100);
            Motor(-10, -10);
            delay(20);
            Motor(1, 1);
          }
        timess = timess + 1;
      }
    if(times > 1)
      {
        do{Motor(-10, -10);}while(robot.adcRead(0) > robot.adcMD(0) || robot.adcRead(8) > robot.adcMD(8));
        Motor(20, 20);
        delay(50);
        Motor(1, 1);
      }
    Motor(20, 20);
    delay(40);
    Motor(1, 1);
  }