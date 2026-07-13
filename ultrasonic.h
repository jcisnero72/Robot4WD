#ifndef ULTRASONIC_H // Define the Ultrasonic header file 
#define ULTRASONIC_H

#include "pico/stdlib.h"

class Ultrasonic
{
private:

    uint trigPin;
    uint echoPin;

public:

    Ultrasonic(uint trigPin, uint echoPin);

    void init();

    float getDistance(); 

};

#endif