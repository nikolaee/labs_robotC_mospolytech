#pragma config(Sensor, S1, touchSensor, sensorTouch)
#pragma config(Sensor, S3, lightSensor, sensorReflection)
#pragma config(Sensor, S4, sonarSensor, sensorSONAR)
#pragma config(Motor, motorB, rightMotor, tmotorNormal, openLoop)
#pragma config(Motor, motorC, leftMotor,  tmotorNormal, openLoop)

// ѕодбери один раз под REMBot в симул€торе:
int TICKS_90        = 220;  // сколько тиков энкодера на поворот 90∞
int TICKS_TO_GOAL   = 900;  // проезд к финишу в тиках
int LINE_THRESHOLD  = 45;   // чЄрное/белое
int SONAR_STOP      = 25;   // см до зоны калибровки
int LINE_LOST_TICKS = 250;  // сколько тиков белого = лини€ кончилась

void stopMotors() {
    motor[motorB] = 0;
    motor[motorC] = 0;
}

void forwardTicks(int ticks, int p) {
    nMotorEncoder[motorB] = 0;
    nMotorEncoder[motorC] = 0;
    motor[motorB] = p;
    motor[motorC] = p;
    while ((abs(nMotorEncoder[motorB]) + abs(nMotorEncoder[motorC])) / 2 < ticks) { }
    stopMotors();
}

void turnRightTicks(int ticks, int p) {
    nMotorEncoder[motorB] = 0;
    nMotorEncoder[motorC] = 0;
    motor[motorB] = p;  // правый назад
    motor[motorC] =  -p;  // левый вперЄд
    while (abs(nMotorEncoder[motorC]) < ticks) { }
    stopMotors();
}

void turnLeftTicks(int ticks, int p) {
    nMotorEncoder[motorB] = 0;
    nMotorEncoder[motorC] = 0;
    motor[motorB] =  -p;
    motor[motorC] = p;
    while (abs(nMotorEncoder[motorB]) < ticks) { }
    stopMotors();
}

task main()
{
    wait1Msec(500); // только чтобы симул€тор стартанул, не дл€ маршрута

    // 1) ≈дем вперЄд до стены по touch-сенсору
    motor[motorB] = 40;
    motor[motorC] = 40;
    while (SensorValue(touchSensor) == 0) { }
    stopMotors();

    // отъехать и повернуть под линию Ч уже по энкодеру, не по времени
    forwardTicks(150, -40);
    turnRightTicks(TICKS_90, 40); // направление подстрой под карту
		forwardTicks(300, 60);
    // 2) Line follower по light-сенсору, пока не доедем до зоны/конца линии
    nMotorEncoder[motorB] = 0;
    int lastBlackTick = 0;

    while (true)
    {
        // ≈сли сонар уже видит зону калибровки Ч выходим из line follower
        if (SensorValue(sonarSensor) <= SONAR_STOP) break;

        if (SensorValue(lightSensor) > LINE_THRESHOLD) // белый
        {
            motor[motorB] = 20;
            motor[motorC] = 50;

            // если долго белый Ч лини€ закончилась
            if (abs(nMotorEncoder[motorB] - lastBlackTick) > LINE_LOST_TICKS)
                break;
        }
        else // чЄрна€ лини€
        {
            motor[motorB] = 50;
            motor[motorC] = 20;
            lastBlackTick = nMotorEncoder[motorB];
        }
    }
    stopMotors();

    // 3) ѕодъезд к зоне калибровки по сонару
    motor[motorB] = 40;
    motor[motorC] = 40;
    while (SensorValue(sonarSensor) > SONAR_STOP) { }
    stopMotors();

    // 4) ‘инальный заезд в goal Ч по энкодеру (и/или сонару)
    turnLeftTicks(TICKS_90, 40); // направление подстрой под карту
    forwardTicks(TICKS_TO_GOAL, 50);

    stopMotors();
}
