// float normalizeAngle(float angle)
// {
//     // รองรับ error ได้ทุกขนาด ไม่ใช่แค่ ±360 เหมือนของเดิม
//     angle = fmod(angle, 360.0);
//     if (angle > 180.0)
//         angle -= 360.0;
//     else if (angle < -180.0)
//         angle += 360.0;
//     return angle;
// }
// void fw(int startSpeed, int normalSpeed, int slowSpeed, float kp,
//         unsigned long distance, int targetAngle, int breakValue)
// {
//     enum DrivePhase { ACCELERATION, CRUISE, DECELERATION, STOP };
//     DrivePhase phase = ACCELERATION;
//     unsigned long startTime = millis();
//     fb = 1;

//     // fw() has historically measured "distance" with millis(), not encoder ticks.
//     // Keep that convention until an encoder-based distance system exists project-wide.
//     const unsigned long accelerationTime = distance / 4;
//     const unsigned long decelerationTime = distance / 4;
//     const unsigned long decelerationStart = distance - decelerationTime;

//     while (millis() - startTime < distance)
//     {
//         imu.update();

//         unsigned long elapsed = millis() - startTime;
//         float baseSpeed;

//         // ACCELERATION: ramp from startSpeed to normalSpeed.
//         if (accelerationTime > 0 && elapsed < accelerationTime)
//         {
//             phase = ACCELERATION;
//             float progress = (float)elapsed / accelerationTime;
//             baseSpeed = startSpeed + (normalSpeed - startSpeed) * progress;
//         }
//         // CRUISE: hold normalSpeed until the final quarter of the timed run.
//         else if (elapsed < decelerationStart)
//         {
//             phase = CRUISE;
//             baseSpeed = normalSpeed;
//         }
//         // DECELERATION: ramp from normalSpeed to slowSpeed.
//         else if (decelerationTime > 0)
//         {
//             phase = DECELERATION;
//             float progress = (float)(elapsed - decelerationStart) / decelerationTime;
//             baseSpeed = normalSpeed + (slowSpeed - normalSpeed) * progress;
//         }
//         else
//         {
//             phase = DECELERATION;
//             baseSpeed = slowSpeed;
//         }

//         // Preserve the gyro-error convention and motor-correction sign from fw().
//         // targetAngle is an absolute yaw target; normalizeAngle handles angle wrap.
        
//         float error = normalizeAngle((float)targetAngle - imu.yaw());
//         float corr = kp * error;

//         int leftSpeed  = baseSpeed + corr;
//         int rightSpeed = baseSpeed - corr;

//         leftSpeed  = constrain(leftSpeed, -100, 100);
//         rightSpeed = constrain(rightSpeed, -100, 100);

//         Motor(leftSpeed, rightSpeed);


//         Serial.print("yaw=");
//         Serial.print(imu.yaw());
//         Serial.print(" error=");
//         Serial.print(error);
//         Serial.print(" corr=");
//         Serial.print(corr);
//         Serial.print(" L=");
//         Serial.print(leftSpeed);
//         Serial.print(" R=");
//         Serial.println(rightSpeed);
//     }
//     // STOP: optional active brake, then explicitly stop both motors.
//     // breakValue is the reverse motor command magnitude; zero preserves stop-only behavior.
//     phase = STOP;
//     lastDegree = targetAngle;
//     int brakeSpeed = constrain(breakValue, 0, 100);
//     if (brakeSpeed > 0)
//     {
//         Motor(-brakeSpeed, -brakeSpeed);
//         delay(20);
//     }
//     Motor(0, 0);
// }
// void bw(int startSpeed, int normalSpeed, int slowSpeed, float kp,
//         unsigned long distance, int targetAngle, int breakValue)
// {
//     enum DrivePhase { ACCELERATION, CRUISE, DECELERATION, STOP };
//     DrivePhase phase = ACCELERATION;
//     unsigned long startTime = millis();
//     fb = 0;

//     const unsigned long accelerationTime = distance / 4;
//     const unsigned long decelerationTime = distance / 4;
//     const unsigned long decelerationStart = distance - decelerationTime;

//     while (millis() - startTime < distance)
//     {
//         imu.update();

//         unsigned long elapsed = millis() - startTime;
//         float baseSpeed;

//         if (accelerationTime > 0 && elapsed < accelerationTime)
//         {
//             phase = ACCELERATION;
//             float progress = (float)elapsed / accelerationTime;
//             baseSpeed = startSpeed + (normalSpeed - startSpeed) * progress;
//         }
//         else if (elapsed < decelerationStart)
//         {
//             phase = CRUISE;
//             baseSpeed = normalSpeed;
//         }
//         else if (decelerationTime > 0)
//         {
//             phase = DECELERATION;
//             float progress = (float)(elapsed - decelerationStart) / decelerationTime;
//             baseSpeed = normalSpeed + (slowSpeed - normalSpeed) * progress;
//         }
//         else
//         {
//             phase = DECELERATION;
//             baseSpeed = slowSpeed;
//         }

//         // Keep the backward gyro-correction direction from the previous bw().
        
//         float error = normalizeAngle((float)targetAngle - imu.yaw());
//         float corr = kp * error;

//         int leftSpeed  = baseSpeed - corr;
//         int rightSpeed = baseSpeed + corr;

//         leftSpeed  = constrain(leftSpeed, -100, 100);
//         rightSpeed = constrain(rightSpeed, -100, 100);

//         Motor(-leftSpeed, -rightSpeed);


//         Serial.print("yaw=");
//         Serial.print(imu.yaw());
//         Serial.print(" error=");
//         Serial.print(error);
//         Serial.print(" corr=");
//         Serial.print(corr);
//         Serial.print(" L=");
//         Serial.print(leftSpeed);
//         Serial.print(" R=");
//         Serial.println(rightSpeed);
//     }

//     // STOP: brake opposite to backward travel, then stop both motors.
//     phase = STOP;
//     lastDegree = targetAngle;
//     int brakeSpeed = constrain(breakValue, 0, 100);
//     if (brakeSpeed > 0)
//     {
//         Motor(brakeSpeed, brakeSpeed);
//         delay(20);
//     }
//     Motor(0, 0);
// }
