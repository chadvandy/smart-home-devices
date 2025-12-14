#pragma once

#include <cstdint>
#include "registers.hpp"

// bme280 contents need to be ported herein.
class ambient_sensor {

};

#define BYTE_TO_BINARY_PATTERN "%c%c%c%c%c%c%c%c"
#define BYTE_TO_BINARY(byte)  \
  ((byte) & 0x80 ? '1' : '0'), \
  ((byte) & 0x40 ? '1' : '0'), \
  ((byte) & 0x20 ? '1' : '0'), \
  ((byte) & 0x10 ? '1' : '0'), \
  ((byte) & 0x08 ? '1' : '0'), \
  ((byte) & 0x04 ? '1' : '0'), \
  ((byte) & 0x02 ? '1' : '0'), \
  ((byte) & 0x01 ? '1' : '0') 

#define BME280_CONCAT_BYTES(msb, lsb)       (((uint16_t)msb << 8) | (uint16_t)lsb)

/// Calibration data.
struct bme280_calibration_data {
    // Calibration coefficient for the first digit of temperature.
    uint16_t dig_t1;

    /*! Calibration coefficient for the temperature sensor */
    int16_t dig_t2;

    /*! Calibration coefficient for the temperature sensor */
    int16_t dig_t3;

    /*! Calibration coefficient for the pressure sensor */
    uint16_t dig_p1;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p2;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p3;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p4;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p5;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p6;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p7;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p8;

    /*! Calibration coefficient for the pressure sensor */
    int16_t dig_p9;

    /*! Calibration coefficient for the humidity sensor */
    uint8_t dig_h1;

    /*! Calibration coefficient for the humidity sensor */
    int16_t dig_h2;

    /*! Calibration coefficient for the humidity sensor */
    uint8_t dig_h3;

    /*! Calibration coefficient for the humidity sensor */
    int16_t dig_h4;

    /*! Calibration coefficient for the humidity sensor */
    int16_t dig_h5;

    /*! Calibration coefficient for the humidity sensor */
    int8_t dig_h6;

    /*! Variable to store the intermediate temperature coefficient */
    int32_t t_fine;
};

struct bme280_data {
    uint32_t pressure;

    int32_t temperature;

    uint32_t humidity;
};

struct bme280_raw_data {
    uint32_t pressure;

    uint32_t temperature;

    uint32_t humidity;
};

enum bme280_interface {
    SPI_INTERFACE,
    I2C_INTERFACE,
};

typedef int8_t (*bme280_write_fnptr_t)(uint8_t register_address, const uint8_t *register_data, uint32_t length, void* interface_ptr);

typedef int8_t (*bme280_read_fnptr_t)(uint8_t register_address, uint8_t *register_data, uint32_t length, void* interface_ptr);

typedef void (*bme280_delay_us_fnptr_t)(uint32_t period, void* interface_ptr);

struct bme280_device {
    uint8_t chip_id;

    enum bme280_interface interface;

    void *interface_pointer;

    struct bme280_calibration_data calibration_data;

    // Pointer to read function.
    bme280_read_fnptr_t read;

    // Pointer to write function.
    bme280_write_fnptr_t write;

    // Pointer to delay function (microseconds).
    bme280_delay_us_fnptr_t delay;
};

void parse_sensor_data(struct bme280_raw_data *raw_data);
void bme280_read_raw(int32_t *humidity, int32_t *pressure, int32_t *temperature);
uint32_t compensate_pressure(const struct bme280_raw_data *raw_data, const struct bme280_calibration_data *calib_data);
uint32_t compensate_humidity(const struct bme280_raw_data *raw_data, const struct bme280_calibration_data *calib_data);
int32_t compensate_temperature(const struct bme280_raw_data *raw_data, struct bme280_calibration_data *calib_data);
void bme280_compensate_data(const struct bme280_raw_data *raw_data, struct bme280_data *comp_data, struct bme280_calibration_data *calib_data);

int8_t get_calibration_data(struct bme280_device *device);