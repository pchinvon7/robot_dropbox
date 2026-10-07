void rotate(int targetAngle, int maxSpeed, float kp, float tolerance)
{
    const int maxTurnSpeed = constrain(abs(maxSpeed), 0, 100);
    const float angleTolerance = abs(tolerance);

    if (maxTurnSpeed == 0)
    {
        lastDegree = targetAngle;
        Motor(0, 0);
        return;
    }

    while (true)
    {
        imu.update();

        // Positive error means the yaw must increase. This follows the existing
        // project convention shown by Motor(30, 1) while waiting for yaw < 70.
        float error = normalizeAngle(targetAngle - imu.yaw());
        if (abs(error) <= angleTolerance)
            break;

        // A P-only output naturally decreases as the target angle is approached.
        int turnSpeed = constrain((int)abs(kp * error), 0, maxTurnSpeed);
        if (turnSpeed == 0)
            turnSpeed = 1;

        if (error > 0)
            Motor(turnSpeed, -turnSpeed);
        else
            Motor(-turnSpeed, turnSpeed);
    }

    lastDegree = targetAngle;
    Motor(0, 0);
}

void fastRotate(float targetAngle, int speed, float kp)
{
    // Match the yaw range handled by normalizeAngle() and the motor limit in fw().
    targetAngle = constrain(targetAngle, -180.0f, 180.0f);
    speed = constrain(speed, 0, 100);
    kp = constrain(kp, 0.0f, 5.0f);

    // Fast arc turns intentionally accept a wider final error than rotate().
    const float fastRotateTolerance = 3.0f;

    // With speed below 2, integer motor commands cannot create a useful arc.
    // kp == 0 likewise means no turn correction.
    if (speed < 2 || kp == 0.0f)
    {
        lastDegree = targetAngle;
        Motor(0, 0);
        return;
    }

    // The outer wheel remains at speed. The inner wheel can stop or reverse
    // slightly, but never reaches the full opposite speed of a spin turn.
    const int minInnerSpeed = -(speed / 3);
    const int maxCorrection = speed - minInnerSpeed;

    while (true)
    {
        imu.update();

        // Keep fw()'s sign convention: yaw - targetAngle.
        float error = normalizeAngle(imu.yaw() - targetAngle);
        if (abs(error) <= fastRotateTolerance)
            break;

        float correction = kp * error;
        int turnDifference = constrain((int)abs(correction), 1, maxCorrection);

        // This creates an arc: one wheel stays forward while the other slows.
        if (error > 0)
            Motor(speed - turnDifference, speed);
        else
            Motor(speed, speed - turnDifference);
    }

    lastDegree = targetAngle;
    Motor(0, 0);
}
