#include <stdio.h>
#include "adxl345.h"

/* Mock I2C register map */
static uint8_t fake_chip[64] = { 0 };

static int fake_i2c_write(uint8_t reg, uint8_t value) {
    if (reg >= 64) return -1;
    fake_chip[reg] = value;
    return 0;
}

static int fake_i2c_read(uint8_t reg, uint8_t* buffer, int length) {
    if (reg + length > 64) return -1;
    for (int i = 0; i < length; i++) {
        buffer[i] = fake_chip[reg + i];
    }
    return 0;
}

int main(void) {
    /* Seed mock register map: DEVID + sample XYZ data (+1g, 0g, -1g) */
    fake_chip[REG_DEVICE_ID] = EXPECTED_ID;

    fake_chip[REG_DATAX0 + 0] = 0x00;  /* X = +256 (+1.00g) */
    fake_chip[REG_DATAX0 + 1] = 0x01;
    fake_chip[REG_DATAX0 + 2] = 0x00;  /* Y = 0    ( 0.00g) */
    fake_chip[REG_DATAX0 + 3] = 0x00;
    fake_chip[REG_DATAX0 + 4] = 0x00;  /* Z = -256 (-1.00g) */
    fake_chip[REG_DATAX0 + 5] = 0xFF;

    adxl345_t sensor = {
        .write_reg = fake_i2c_write,
        .read_reg = fake_i2c_read
    };

    if (adxl345_init(&sensor) != 0) {
        printf("ERROR: Sensor init failed!\n");
        return -1;
    }
    printf("Sensor initialized successfully!\n");

    adxl345_accel_t accel;
    if (adxl345_read_xyz(&sensor, &accel) != 0) {
        printf("ERROR: Failed to read acceleration data!\n");
        return -1;
    }

    printf("Measured Acceleration -> X: %.2fg | Y: %.2fg | Z: %.2fg\n",
        accel.x, accel.y, accel.z);

    return 0;
}