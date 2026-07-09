#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/pwm.h"

//==================================================
// MOTOR PINS
//==================================================

#define M1_IN1 18
#define M1_IN2 19

#define M2_IN1 20
#define M2_IN2 21

#define M3_IN1 6
#define M3_IN2 7

#define M4_IN1 8
#define M4_IN2 9

//==================================================
// PWM STRUCT
//==================================================

struct MotorPWM
{
    uint pin1;
    uint pin2;

    uint slice1;
    uint slice2;

    uint channel1;
    uint channel2;
};

//==================================================
// INIT MOTOR
//==================================================

void motor_init(MotorPWM &m)
{
    gpio_set_function(m.pin1, GPIO_FUNC_PWM);
    gpio_set_function(m.pin2, GPIO_FUNC_PWM);

    m.slice1 = pwm_gpio_to_slice_num(m.pin1);
    m.slice2 = pwm_gpio_to_slice_num(m.pin2);

    m.channel1 = pwm_gpio_to_channel(m.pin1);
    m.channel2 = pwm_gpio_to_channel(m.pin2);

    pwm_config config = pwm_get_default_config();

    pwm_config_set_clkdiv(&config,125.0f);
    pwm_config_set_wrap(&config,255);

    pwm_init(m.slice1,&config,true);

    if(m.slice1 != m.slice2)
        pwm_init(m.slice2,&config,true);

    pwm_set_chan_level(m.slice1,m.channel1,0);
    pwm_set_chan_level(m.slice2,m.channel2,0);
}

//==================================================
// FORWARD
//==================================================

void motor_forward(MotorPWM &m,uint8_t speed)
{
    pwm_set_chan_level(m.slice1,m.channel1,speed);
    pwm_set_chan_level(m.slice2,m.channel2,0);
}

//==================================================
// BACKWARD
//==================================================

void motor_backward(MotorPWM &m,uint8_t speed)
{
    pwm_set_chan_level(m.slice1,m.channel1,0);
    pwm_set_chan_level(m.slice2,m.channel2,speed);
}

//==================================================
// STOP
//==================================================

void motor_stop(MotorPWM &m)
{
    pwm_set_chan_level(m.slice1,m.channel1,0);
    pwm_set_chan_level(m.slice2,m.channel2,0);
}

//==================================================
// MAIN
//==================================================

int main()
{
    stdio_init_all();

    MotorPWM M1={M1_IN1,M1_IN2};
    MotorPWM M2={M2_IN2,M2_IN1};
    MotorPWM M3={M3_IN2,M3_IN1};
    MotorPWM M4={M4_IN2,M4_IN1};

    motor_init(M1);
    motor_init(M2);
    motor_init(M3);
    motor_init(M4);

    while(true)
    {
        printf("Forward\n");

        motor_forward(M1,170);
        motor_forward(M2,170);
        motor_forward(M3,170);
        motor_forward(M4,170);

        sleep_ms(3000);

        printf("Stop\n");

        motor_stop(M1);
        motor_stop(M2);
        motor_stop(M3);
        motor_stop(M4);

        sleep_ms(1500);

        printf("Backward\n");

        motor_backward(M1,170);
        motor_backward(M2,170);
        motor_backward(M3,170);
        motor_backward(M4,170);

        sleep_ms(3000);

        printf("Stop\n");

        motor_stop(M1);
        motor_stop(M2);
        motor_stop(M3);
        motor_stop(M4);

        sleep_ms(1500);
    }
}