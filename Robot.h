#ifndef ROBOT_H
#define ROBOT_H

#include "Motor.h"
#include "Ultrasonic.h"

class Robot
{
private:

    Motor M1;
    Motor M2;
    Motor M3;
    Motor M4;

    Ultrasonic ultrasonic;

public:

    Robot();

    void init();
    void forward(uint8_t speed);
    void backward(uint8_t speed);
    void left(uint8_t speed);
    void right(uint8_t speed);
    void stop();
    void obstacleAvoidance();
    float getDistance();
};

#endif