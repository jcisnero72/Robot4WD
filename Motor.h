#ifndef MOTOR_H
#define MOTOR_H

#include "pico/stdlib.h"
#include <stdint.h>
#include <cstdint>

class Motor
{
private: // Private member variables

    uint pin1; //mOtor pin 1
    uint pin2; //mOTOR pin 2

    uint slice1; //pwm slice 1 - 2 CHANNELS
    uint slice2;

    uint channel1;
    uint channel2; // TO CHANGE DUTY CYCLE WE WILL NEED SLICE + CHANNEL

    static const uint16_t PWM_WRAP = 255;

    void setDuty(uint slice,
                 uint channel,
                 uint8_t duty); // funtion to set the duty cycle of a specific slice and channel
        // Private member functions. only one that talks to the hardare is setDuty, which is called by the public functions forward, backward, and stop.
public:

    Motor(uint in1, uint in2); // Constructor to initialize the motor with two GPIO pins.

    void init(); // Initialize the motor by setting the GPIO pins to PWM function and configuring the PWM slices and channels.

    void forward(uint8_t speed);

    void backward(uint8_t speed);

    void stop();
};

#endif