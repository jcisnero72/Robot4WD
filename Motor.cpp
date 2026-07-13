#include "Motor.h" //include the header file for the Motor class

#include "hardware/pwm.h" //belongs to the pico-sdk, provides functions for controlling PWM on the RP2040 microcontroller

Motor::Motor(uint in1, uint in2) // Constructor to initialize the motor with two GPIO pins.
{
    pin1 = in1;
    pin2 = in2;
}

void Motor::init()
{
    gpio_set_function(pin1, GPIO_FUNC_PWM); // Set the GPIO pin to PWM function
    gpio_set_function(pin2, GPIO_FUNC_PWM);

    slice1 = pwm_gpio_to_slice_num(pin1); // Get the PWM slice number for the first pin
    slice2 = pwm_gpio_to_slice_num(pin2);

    channel1 = pwm_gpio_to_channel(pin1); // Get the PWM channel number for the first pin
    channel2 = pwm_gpio_to_channel(pin2);

    pwm_config config = pwm_get_default_config(); // Get the default PWM configuration

    pwm_config_set_clkdiv(&config, 125.0f); // Set the clock divider for the PWM configuration. This determines the frequency of the PWM signal. A higher value results in a lower frequency.
    pwm_config_set_wrap(&config, PWM_WRAP); // Set the wrap value for the PWM configuration. This determines the maximum value of the PWM counter. The duty cycle is calculated as (duty / wrap) * 100%.

    pwm_init(slice1, &config, true); // Initialize the PWM slice with the specified configuration. The third parameter indicates whether to start the PWM immediately.

    if(slice2 != slice1) // Check if the second pin is on a different PWM slice. If it is, initialize that slice as well.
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