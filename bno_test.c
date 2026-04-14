#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "bno08x.h"

#define I2C_PORT i2c0
#define SDA_PIN  0
#define SCL_PIN  1

int main(void) {
    stdio_init_all();

    i2c_init(I2C_PORT, 1000 * 1000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    sleep_ms(2000);

    printf("BNO08x init start...\n");

    if (!bno08x_init(I2C_PORT, 0)) {
        printf("BNO08x init FAILED\n");
        while (1) {
            sleep_ms(1000);
        }
    }

    printf("BNO08x init OK, addr=0x%02X\n", bno08x_get_address());

    if (!bno08x_enable_feature(BNO_REPORT_ACCELEROMETER, BNO_DEFAULT_REPORT_INTERVAL_US)) {
        printf("enable accel failed\n");
    }
    if (!bno08x_enable_feature(BNO_REPORT_LINEAR_ACCELERATION, BNO_DEFAULT_REPORT_INTERVAL_US)) {
        printf("enable linear accel failed\n");
    }
    if (!bno08x_enable_feature(BNO_REPORT_GYROSCOPE, BNO_DEFAULT_REPORT_INTERVAL_US)) {
        printf("enable gyro failed\n");
    }
    if (!bno08x_enable_feature(BNO_REPORT_ROTATION_VECTOR, BNO_DEFAULT_REPORT_INTERVAL_US)) {
        printf("enable rotation vector failed\n");
    }

    printf("BNO08x feature enable done\n");

    bno08x_quat_t init_q = {
        .w = 0.9971924f,
        .x = -0.01263428f,
        .y = -0.07397461f,
        .z = 0.0003051758f
    };

    int cpt = 0;

    while (1) {
        float ax, ay, az;
        float lax, lay, laz;
        float gx, gy, gz;
        float w, x, y, z;

        bool ok_acc = bno08x_read_accel(&ax, &ay, &az);
        bool ok_lacc = bno08x_read_linear_accel(&lax, &lay, &laz);
        bool ok_gyro = bno08x_read_gyro(&gx, &gy, &gz);
        bool ok_quat = bno08x_read_quaternion(&w, &x, &y, &z);

        if (ok_acc) {
            printf("ACC   : %.3f %.3f %.3f\n", ax, ay, az);
        } else {
            printf("ACC   : not ready\n");
        }

        if (ok_lacc) {
            printf("LACC  : %.3f %.3f %.3f\n", lax, lay, laz);
        } else {
            printf("LACC  : not ready\n");
        }

        if (ok_gyro) {
            printf("GYRO  : %.3f %.3f %.3f\n", gx, gy, gz);
        } else {
            printf("GYRO  : not ready\n");
        }

        if (ok_quat) {
            printf("QUAT  : %.5f %.5f %.5f %.5f\n", w, x, y, z);

            bno08x_quat_t q_now = { .w = w, .x = x, .y = y, .z = z };
            bno08x_quat_t q_corr = bno08x_apply_reference(init_q, q_now);
            bno08x_euler_t e = bno08x_quat_to_euler_deg(q_corr);

            printf("EULER : R=%.2f P=%.2f Y=%.2f\n", e.roll_deg, e.pitch_deg, e.yaw_deg);
        } else {
            printf("QUAT  : not ready\n");
        }

        printf("\n");

        cpt++;
        if (cpt >= 10) {
            bno08x_tare(7, 2);
            cpt = 0;
            printf("tare sent\n");
        }

        sleep_ms(100);
    }
}