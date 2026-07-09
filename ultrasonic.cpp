#include "Ultrasonic.h"
#define ULTRASONIC_TIMEOUT_US 30000

Ultrasonic::Ultrasonic(uint trigPin, uint echoPin)
{
    this->trigPin = trigPin;
    this->echoPin = echoPin;
}

void Ultrasonic::init()
{
    gpio_init(trigPin);
    gpio_set_dir(trigPin, GPIO_OUT);

    gpio_init(echoPin);
    gpio_set_dir(echoPin, GPIO_IN);

    gpio_put(trigPin,0);
}

float Ultrasonic::getDistance()
{
    //--------------------------------------------------
    // Send Trigger Pulse
    //--------------------------------------------------

    gpio_put(trigPin, 0);
    sleep_us(2);

    gpio_put(trigPin, 1);
    sleep_us(10);

    gpio_put(trigPin, 0);

    //--------------------------------------------------
    // Wait for Echo to go HIGH
    //--------------------------------------------------

    uint64_t timeout = time_us_64();

    while (gpio_get(echoPin) == 0)
    {
        if (time_us_64() - timeout > ULTRASONIC_TIMEOUT_US)
        {
            return -1.0f;
        }
    }

    //--------------------------------------------------
    // Save start time
    //--------------------------------------------------

    uint64_t startTime = time_us_64();

    //--------------------------------------------------
    // Wait for Echo to go LOW
    //--------------------------------------------------

    while (gpio_get(echoPin) == 1)
    {
        // Wait
    }

    //--------------------------------------------------
    // Save End Time
    //--------------------------------------------------

    uint64_t endTime = time_us_64();

    //--------------------------------------------------
    // Calculate Pulse Width
    //--------------------------------------------------

    uint64_t pulseWidth = endTime - startTime;

    //--------------------------------------------------
    // Calculate Distance
    //--------------------------------------------------

    float distance = (pulseWidth * 0.0343f) / 2.0f;

    return distance;
}