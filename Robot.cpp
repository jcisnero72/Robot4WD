#include <stdio.h>

#include "Robot.h"

Robot::Robot() // Constructor to initialize the Robot class with four motors and an ultrasonic sensor
    : M1(18,19),
      M2(20,21),
      M3(6,7),
      M4(8,9),
      ultrasonic(4,5)
{

}

void Robot::init() // Initialize the robot by initializing the motors and the ultrasonic sensor
{
    M1.init();
    M2.init();
    M3.init();
    M4.init();
    ultrasonic.init();
}

void Robot::backward(uint8_t speed)
{
    M1.backward(speed);
    M2.forward(speed);
    M3.forward(speed);
    M4.forward(speed);
}

void Robot::forward(uint8_t speed)
{
    M1.forward(speed);
    M2.backward(speed);
    M3.backward(speed);
    M4.backward(speed);
}

void Robot::left(uint8_t speed)
{
    M1.backward(speed);
    M2.backward(speed);

    M3.forward(speed);
    M4.forward(speed);
}

void Robot::right(uint8_t speed)
{
    M1.forward(speed);
    M2.forward(speed);

    M3.backward(speed);
    M4.backward(speed);
}

void Robot::stop()
{
    M1.stop();
    M2.stop();
    M3.stop();
    M4.stop();
}

float Robot::getDistance()
{
    return ultrasonic.getDistance();
}

//void Robot::obstacleAvoidance()
//{
//    float distance = ultrasonic.getDistance();
//
//    if(distance < 0)
//    {
//        stop();
//        return;
//    }
//
//    if(distance <= 20.0f)
//    {
//        stop();
//    }
//    else
//    {
//        forward();
//    }
//}

void Robot::obstacleAvoidance()
{
    float distance = getDistance();

    printf("Distance: %.2f cm\n", distance);

    //if there was a timeout
    if(distance < 0)
    {
        stop();
        return;
    }

    // Clear path
    if(distance > 30.0f)
    {
        forward(200);
        return;
    }

    //------------------------------------------------
    // Obstacle detected, perform avoidance maneuver
    //------------------------------------------------

    stop();
    sleep_ms(200);

    backward(180);
    sleep_ms(400);

    stop();
    sleep_ms(200);

    left(180);
    sleep_ms(500);

    stop();
    sleep_ms(200);
}