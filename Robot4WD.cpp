#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/timer.h"
#include "hardware/uart.h"

#include "Robot.h"

//==================================================
// SPI DEFINES
//==================================================

#define SPI_PORT spi0

#define PIN_MISO 0
#define PIN_CS   1
#define PIN_SCK  2
#define PIN_MOSI 3

//==================================================
// I2C DEFINES
//==================================================

#define I2C_PORT i2c0

#define I2C_SDA 26
#define I2C_SCL 27

//==================================================
// UART DEFINES
//==================================================

#define UART_ID uart1
#define BAUD_RATE 115200

#define UART_TX_PIN 4
#define UART_RX_PIN 5

//==================================================
// PIO BLINK
//==================================================


//==================================================
// TIMER CALLBACK
//==================================================

int64_t alarm_callback(alarm_id_t id,
                       void *user_data)
{
    printf("Timer callback!\n");
    return 0;
}

//==================================================
// MAIN
//==================================================

int main()
{
    stdio_init_all();

    //------------------------------------------------
    // SPI
    //------------------------------------------------


    gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);

    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);

    //------------------------------------------------
    // I2C
    //------------------------------------------------


    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    //------------------------------------------------
    // Timer
    //------------------------------------------------

    add_alarm_in_ms(
        2000,
        alarm_callback,
        NULL,
        true);

    //------------------------------------------------
    // UART
    //------------------------------------------------

    uart_init(UART_ID, BAUD_RATE);

    gpio_set_function(UART_TX_PIN,
                      GPIO_FUNC_UART);

    gpio_set_function(UART_RX_PIN,
                      GPIO_FUNC_UART);

    uart_puts(UART_ID,
              "UART Ready!\n");

//------------------------------------------------
// Create Robot
//------------------------------------------------

    Robot robot;

    robot.init();

    //------------------------------------------------
    // Main Loop
    //------------------------------------------------
        
    stdio_init_all();

    while(true)
    {
        robot.obstacleAvoidance();
    }

    return 0;
}