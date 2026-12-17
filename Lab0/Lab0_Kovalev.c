#pragma config(Motor,  motorB,          rightMotor,     tmotorNormal, openLoop)
#pragma config(Motor,  motorC,          leftMotor,      tmotorNormal, openLoop)

task main()
{
    wait1Msec(2000);


    motor[rightMotor] = 70;
    motor[leftMotor]  = 70;
    wait1Msec(2800);

    motor[rightMotor] = 50;
    motor[leftMotor]  = -50;
    wait1Msec(800);

    motor[rightMotor] = 70;
    motor[leftMotor]  = 70;
    wait1Msec(3000);

    motor[rightMotor] = -50;
    motor[leftMotor]  = 50;
    wait1Msec(800);

    motor[rightMotor] = 80;
    motor[leftMotor]  = 80;
    wait1Msec(3000);


    motor[rightMotor] = -50;
    motor[leftMotor]  = 50;
    wait1Msec(800);


    motor[rightMotor] = 50;
    motor[leftMotor]  = 50;
    wait1Msec(1800);

    motor[rightMotor] = 0;
    motor[leftMotor]  = 0;
}
