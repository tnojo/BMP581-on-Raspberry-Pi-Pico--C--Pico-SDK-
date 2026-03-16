#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/stdio_usb.h"
#include "hardware/i2c.h"
#include "bme280.h"

#define I2C_PORT i2c1
#define I2C_SDA  30
#define I2C_SCL  31

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) {
        sleep_ms(10);
    }
    sleep_ms(200);

    printf("BOOT OK\r\n");

    i2c_init(I2C_PORT, 100 * 1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    bme280_t bme;
    bme.i2c = I2C_PORT;
    bme.addr = BME280_I2C_ADDR_PRIMARY;   // 0x76
    bme.flag_use = true;
    bme.time_out = 10;

    if (!bme280_init(&bme)) {
        printf("BME280 init failed\r\n");
        while (1) {
            sleep_ms(1000);
        }
    }

    printf("BME280 init OK\r\n");

    while (true) {
        float temp_c, hum_pct, press_hpa;

        if (bme280_main(&bme, &temp_c, &hum_pct, &press_hpa)) {
            printf("Temp: %.2f C, Hum: %.2f %%, Press: %.2f hPa\r\n",
                   temp_c, hum_pct, press_hpa);
        } else {
            printf("BME280 read error\r\n");
        }

        sleep_ms(1000);
    }
}