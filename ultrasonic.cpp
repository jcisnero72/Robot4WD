#include "Ultrasonic.h" // Include the header file for the Ultrasonic class
#define ULTRASONIC_TIMEOUT_US 30000 // Define a timeout value for the ultrasonic sensor in microseconds. 
//This is used to prevent the program from getting stuck in an infinite loop if no echo is received. 
//The value of 30000 microseconds corresponds to a maximum distance of approximately 5 meters, which is a reasonable range for most ultrasonic sensors.

Ultrasonic::Ultrasonic(uint trigPin, uint echoPin)
{
    this->trigPin = trigPin; // Assign the provided trigger pin to the class member variable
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

    gpio_put(trigPin, 0); // Ensure the trigger pin is low before sending the pulse
    sleep_us(2);

    gpio_put(trigPin, 1);
    sleep_us(10);

    gpio_put(trigPin, 0);

    //--------------------------------------------------
    // Wait for Echo to go HIGH
    //--------------------------------------------------

    uint64_t timeout = time_us_64();

    while (gpio_get(echoPin) == 0) // Wait for the echo pin to go high, indicating that the pulse has been sent and the sensor is waiting for the echo
    {
        if (time_us_64() - timeout > ULTRASONIC_TIMEOUT_US) // Check if the waiting time exceeds the defined timeout value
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

    float distance = (pulseWidth * 0.0343f) / 2.0f; // Calculate the distance in centimeters using the speed of sound (0.0343 cm/us) and dividing by 2 to account for the round trip of the pulse

    return distance;
}