#include "adxl345.h"
#include <stddef.h>

int adxl345_init(const adxl345_t* dev) {
    uint8_t id = 0;

    if (dev == NULL || dev->read_reg == NULL || dev->write_reg == NULL) {
        return -1;
    }

    if (dev->read_reg(REG_DEVICE_ID, &id, 1) != 0 || id != EXPECTED_ID) {
        return -1;
    }

    /* Full-resolution mode, +/-4g range (FULL_RES = 1, Range = 01) */
    if (dev->write_reg(REG_DATA_FORMAT, 0x09) != 0) {
        return -1;
    }

    /* Enable measurement mode (Measure bit = 1) */
    if (dev->write_reg(REG_POWER_CTL, 0x08) != 0) {
        return -1;
    }

    return 0;
}

int adxl345_read_xyz(const adxl345_t* dev, adxl345_accel_t* accel) {
    uint8_t raw[6];

    if (dev == NULL || accel == NULL || dev->read_reg == NULL) {
        return -1;
    }

    /* 6-byte burst read (DATAX0..DATAZ1) */
    if (dev->read_reg(REG_DATAX0, raw, 6) != 0) {
        return -1;
    }

    /* Reconstruct little-endian signed 16-bit two's-complement values */
    int16_t raw_x = (int16_t)(((uint16_t)raw[1] << 8) | raw[0]);
    int16_t raw_y = (int16_t)(((uint16_t)raw[3] << 8) | raw[2]);
    int16_t raw_z = (int16_t)(((uint16_t)raw[5] << 8) | raw[4]);

    accel->x = raw_x * SCALE_FACTOR_G;
    accel->y = raw_y * SCALE_FACTOR_G;
    accel->z = raw_z * SCALE_FACTOR_G;

    return 0;
}