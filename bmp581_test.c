#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "bmp581.h"

#define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1

int main()
{
    i2c_init(I2C_PORT, 400 * 1000);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    stdio_init_all();
    sleep_ms(40); // USBシリアルの接続待ち

    bmp581_t bmp;
    bmp.i2c = I2C_PORT;
    bmp.addr = BMP581_I2C_ADDR;

    if (!bmp581_init(&bmp))
    {
        while (1)
        {
            sleep_ms(500);
        }
    }

    while (true)
    {
        float temp_c, press_pa;
        if (bmp581_main(&bmp, &temp_c, &press_pa))
        {
            printf("Temperature: %.2f °C, Pressure: %.2f Pa\n", temp_c, press_pa);
        }
        sleep_ms(20);
    }
}
