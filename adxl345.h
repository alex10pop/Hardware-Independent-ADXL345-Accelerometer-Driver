#ifndef ADXL345_H
#define ADXL345_H

#include <stdint.h>

/* ADXL345 Register Map */
#define REG_DEVICE_ID   0x00
#define REG_POWER_CTL   0x2D
#define REG_DATA_FORMAT 0x31
#define REG_DATAX0      0x32

#define EXPECTED_ID     0xE5
#define SCALE_FACTOR_G  0.0039f  /* 3.9 mg/LSB in full-resolution mode */

/* Hardware Abstraction Layer (HAL) function pointers */
typedef int (*i2c_write_fn)(uint8_t reg, uint8_t value);
typedef int (*i2c_read_fn)(uint8_t reg, uint8_t* buffer, int length);

typedef struct {
    i2c_write_fn write_reg;
    i2c_read_fn  read_reg;
} adxl345_t;

typedef struct {
    float x;
    float y;
    float z;
} adxl345_accel_t;

int adxl345_init(const adxl345_t* dev);
int adxl345_read_xyz(const adxl345_t* dev, adxl345_accel_t* accel);

#endif