#ifndef MOTOR_H
#define MOTOR_H

#include "pico/stdlib.h"
#include <stdint.h>
#include <cstdint>

class Motor
{
private:

    uint pin1;
    uint pin2;

    uint slice1;
    uint slice2;

    uint channel1;
    uint channel2;

    static const uint16_t PWM_WRAP = 255;

    void setDuty(uint slice,
                 uint channel,
                 uint8_t duty);

public:

    Motor(uint in1, uint in2);

    void init();

    void forward(uint8_t speed);

    void backward(uint8_t speed);

    void stop();
};

#endif