#include "Motor.h"

#include "hardware/pwm.h"

Motor::Motor(uint in1, uint in2)
{
    pin1 = in1;
    pin2 = in2;
}

void Motor::init()
{
    gpio_set_function(pin1, GPIO_FUNC_PWM);
    gpio_set_function(pin2, GPIO_FUNC_PWM);

    slice1 = pwm_gpio_to_slice_num(pin1);
    slice2 = pwm_gpio_to_slice_num(pin2);

    channel1 = pwm_gpio_to_channel(pin1);
    channel2 = pwm_gpio_to_channel(pin2);

    pwm_config config = pwm_get_default_config();

    pwm_config_set_clkdiv(&config, 125.0f);
    pwm_config_set_wrap(&config, PWM_WRAP);

    pwm_init(slice1, &config, true);

    if(slice2 != slice1)
    {
        pwm_init(slice2, &config, true);
    }

    stop();
}

void Motor::setDuty(uint slice,
                    uint channel,
                    uint8_t duty)
{
    pwm_set_chan_level(slice,
                       channel,
                       duty);
}

void Motor::forward(uint8_t speed)
{
    setDuty(slice1, channel1, speed);
    setDuty(slice2, channel2, 0);
}

void Motor::backward(uint8_t speed)
{
    setDuty(slice1, channel1, 0);
    setDuty(slice2, channel2, speed);
}

void Motor::stop()
{
    setDuty(slice1, channel1, 0);
    setDuty(slice2, channel2, 0);
}