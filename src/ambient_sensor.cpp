#include <stdio.h>

#include "ambient_sensor.hpp"

void parse_sensor_data(struct bme280_raw_data *raw_data) {
    uint8_t reg_data[8];
    read_registers(0xF7, reg_data, 8);

    uint32_t data_xlsb;
    uint32_t data_lsb;
    uint32_t data_msb;

    data_msb = (uint32_t)(reg_data[0] << 12);
    data_lsb = (uint32_t)(reg_data[1] << 4);
    data_xlsb = (uint32_t)(reg_data[2] >> 4);
    raw_data->pressure = data_msb | data_lsb | data_xlsb;

    data_msb = (uint32_t)(reg_data[3] << 12);
    data_lsb = (uint32_t)(reg_data[4] << 4);
    data_xlsb = (uint32_t)(reg_data[5] >> 4);
    raw_data->temperature = data_msb | data_lsb | data_xlsb;

    data_msb = (uint32_t)(reg_data[6] << 8);
    data_lsb = (uint32_t)reg_data[7];
    raw_data->humidity = data_msb | data_lsb;
}

void bme280_read_raw(int32_t *humidity, int32_t *pressure, int32_t *temperature) {
    // 0xF7 - 0xF9 = pressure.
    // 0xF7 contains MSB, 19-12
    // 0xF8 contains middle bits, 11-4
    // 0xF9 contains lowest bits, 3-0, at 7 6 5 4.
    uint8_t buffer[8];

    // 0xFA - 0xFC contains temperature
    // Same pattern as pressure.
    // 0xFa = msb, 19-12
    // 0xFB = middle, 11-4
    // 0xFC = lowest, 3-0

    // 0xFD - 0xFE contain humidity
    // Only two bytes
    // 0xFD = 15-8
    // 0xFE = 7-0

    // read just the first register
    read_registers(0xF7, &buffer[0], 1);

    printf(BYTE_TO_BINARY_PATTERN "\n", BYTE_TO_BINARY(buffer[0]));

    read_registers(0xF8, &buffer[1], 1);
    printf(BYTE_TO_BINARY_PATTERN "\n", BYTE_TO_BINARY(buffer[1]));

    // Read 8 registers.
    read_registers(0xF7, buffer, 8);

    // Print 8 registers.
    printf(
        "All 8 registers:\n\t0xF7:\t%c%c%c%c%c%c%c%c\n\t0xF8:\t%c%c%c%c%c%c%c%c\n\t0xF9:\t%c%c%c%c%c%c%c%c\n\t0xFA:\t%c%c%c%c%c%c%c%c\n\t0xFB:\t%c%c%c%c%c%c%c%c\n\t0xFC:\t%c%c%c%c%c%c%c%c\n\t0xFD:\t%c%c%c%c%c%c%c%c\n\t0xFE:\t%c%c%c%c%c%c%c%c\n", 
        BYTE_TO_BINARY(buffer[0]), 
        BYTE_TO_BINARY(buffer[1]), 
        BYTE_TO_BINARY(buffer[2]), 
        BYTE_TO_BINARY(buffer[3]), 
        BYTE_TO_BINARY(buffer[4]), 
        BYTE_TO_BINARY(buffer[5]), 
        BYTE_TO_BINARY(buffer[6]), 
        BYTE_TO_BINARY(buffer[7])
    );

    // printf("%c%c%c%c%c%c%c%c", BYTE_TO_BINARY(buffer));
    // printf("%d%d%d%d%d%d%d%d", buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5], buffer[6], buffer[7], buffer[8]);

    uint32_t data_msb, data_lsb, data_xlsb;

    // the uint32_t that's exported for pressure should be made of the following
    // bits:
    // 00000000
    // 0000[MSB7:4]
    // [MSB3:0][LSB7:4]
    // [LSB3:0][XLSB]
    // 0xF7 is "press_msb", and should be tossed into the 
    // Grab the three bytes and move them into positions 19-0.
    data_msb = (uint32_t)(buffer[0] << 12);
    data_lsb = (uint32_t)(buffer[1] << 4);
    data_xlsb = (uint32_t)(buffer[2] >> 4);

    // unsigned int test;

    printf("\tPressure byte conversion:\n\t\t%02x\n\t\t%02x\n\t\t%02x", data_msb, data_lsb, data_xlsb);

    // printf("Pressure bytes are:\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n", 
    //     BYTE_TO_BINARY(data_msb), BYTE_TO_BINARY(data_lsb), BYTE_TO_BINARY(data_xlsb));

    // printf("\tPressure bytes are:\n\t\t%x\n\t\t%x\n\t\t%x\n\t\t%x\n",
    //     (unsigned char)0x00000000,
    //     buffer[0],
    //     buffer[1],
    //     buffer[2]
    // );

    // OR them up into the pressure.
    *pressure = data_msb | data_lsb | data_xlsb;

    printf("Pressure is:\n\t%x\n", pressure);

    // Grab the three bytes and move them into positions 19-0.
    data_msb = (uint32_t)buffer[3] << 12;
    data_lsb = (uint32_t)buffer[4] << 4;
    data_xlsb = (uint32_t)buffer[5] >> 4;

    printf("Temperature bytes are:\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n", 
        BYTE_TO_BINARY(data_msb), BYTE_TO_BINARY(data_lsb), BYTE_TO_BINARY(data_xlsb));

    *temperature = data_msb | data_lsb | data_xlsb;

    printf("Temperature is:\n\t%f\n", temperature);

    data_msb = (uint32_t)buffer[6] << 8;
    data_lsb = (uint32_t)buffer[7];

    printf("Humidity bytes are:\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n", 
        BYTE_TO_BINARY(data_msb), BYTE_TO_BINARY(data_lsb));

    *humidity = data_msb |data_lsb;

    printf("Humidity is:\n\t%f\n", humidity);
    
    // *pressure = ((uint32_t) buffer[0] << 12) | ((uint32_t) buffer[1] << 4) | (buffer[2] >> 4);
    // *temperature = ((uint32_t) buffer[3] << 12) | ((uint32_t) buffer[4] << 4) | (buffer[5] >> 4);
    // *humidity = (uint32_t) buffer[6] << 8 | buffer[7];
}

uint32_t compensate_pressure(const struct bme280_raw_data *raw_data, const struct bme280_calibration_data *calib_data) {
    int64_t var1;
    int64_t var2;
    int64_t var3;
    int64_t var4;
    uint32_t pressure;
    uint32_t pressure_min = 3000000;
    uint32_t pressure_max = 11000000;

    var1 = ((int64_t)calib_data->t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)calib_data->dig_p6;
    var2 = var2 + ((var1 * (int64_t)calib_data->dig_p5) * 131072);
    var2 = var2 + (((int64_t)calib_data->dig_p4) * 34359738368);
    var1 = ((var1 * var1 * (int64_t)calib_data->dig_p3) / 256) + ((var1 * ((int64_t)calib_data->dig_p2) * 4096));
    var3 = ((int64_t)1) * 140737488355328;
    var1 = (var3 + var1) * ((int64_t)calib_data->dig_p1) / 8589934592;

    /* To avoid divide by zero exception */
    if (var1 != 0)
    {
        var4 = 1048576 - raw_data->pressure;
        var4 = (((var4 * INT64_C(2147483648)) - var2) * 3125) / var1;
        var1 = (((int64_t)calib_data->dig_p9) * (var4 / 8192) * (var4 / 8192)) / 33554432;
        var2 = (((int64_t)calib_data->dig_p8) * var4) / 524288;
        var4 = ((var4 + var1 + var2) / 256) + (((int64_t)calib_data->dig_p7) * 16);
        pressure = (uint32_t)(((var4 / 2) * 100) / 128);

        if (pressure < pressure_min)
        {
            pressure = pressure_min;
        }
        else if (pressure > pressure_max)
        {
            pressure = pressure_max;
        }
    }
    else
    {
        pressure = pressure_min;
    }

    return pressure;
}

uint32_t compensate_humidity(const struct bme280_raw_data *raw_data,
                                    const struct bme280_calibration_data *calib_data)
{
    int32_t var1;
    int32_t var2;
    int32_t var3;
    int32_t var4;
    int32_t var5;
    uint32_t humidity;
    uint32_t humidity_max = 102400;

    var1 = calib_data->t_fine - ((int32_t)76800);
    var2 = (int32_t)(raw_data->humidity * 16384);
    var3 = (int32_t)(((int32_t)calib_data->dig_h4) * 1048576);
    var4 = ((int32_t)calib_data->dig_h5) * var1;
    var5 = (((var2 - var3) - var4) + (int32_t)16384) / 32768;
    var2 = (var1 * ((int32_t)calib_data->dig_h6)) / 1024;
    var3 = (var1 * ((int32_t)calib_data->dig_h3)) / 2048;
    var4 = ((var2 * (var3 + (int32_t)32768)) / 1024) + (int32_t)2097152;
    var2 = ((var4 * ((int32_t)calib_data->dig_h2)) + 8192) / 16384;
    var3 = var5 * var2;
    var4 = ((var3 / 32768) * (var3 / 32768)) / 128;
    var5 = var3 - ((var4 * ((int32_t)calib_data->dig_h1)) / 16);
    var5 = (var5 < 0 ? 0 : var5);
    var5 = (var5 > 419430400 ? 419430400 : var5);
    humidity = (uint32_t)(var5 / 4096);

    if (humidity > humidity_max)
    {
        humidity = humidity_max;
    }

    return humidity;
}

int32_t compensate_temperature(const struct bme280_raw_data *raw_data, struct bme280_calibration_data *calib_data) {
    int32_t var1;
    int32_t var2;
    int32_t temperature;
    int32_t temperature_min = -4000;
    int32_t temperature_max = 8500;

    var1 = (int32_t)((raw_data->temperature / 8) - ((int32_t)calib_data->dig_t1 * 2));
    var1 = (var1 * ((int32_t)calib_data->dig_t2)) / 2048;
    var2 = (int32_t)((raw_data->temperature / 16) - ((int32_t)calib_data->dig_t1));
    var2 = (((var2 * var2) / 4096) * ((int32_t)calib_data->dig_t3)) / 16384;
    calib_data->t_fine = var1 + var2;
    temperature = (calib_data->t_fine * 5 + 128) / 256;

    if (temperature < temperature_min)
    {
        temperature = temperature_min;
    }
    else if (temperature > temperature_max)
    {
        temperature = temperature_max;
    }

    return temperature;
}

void bme280_compensate_data(const struct bme280_raw_data *raw_data, struct bme280_data *comp_data, struct bme280_calibration_data *calib_data)
{
    // Zero-initialize.
    comp_data->humidity = 0;
    comp_data->temperature = 0;
    comp_data->pressure = 0;

    comp_data->humidity = compensate_humidity(raw_data, calib_data);
    comp_data->pressure = compensate_pressure(raw_data, calib_data);
    comp_data->temperature = compensate_temperature(raw_data, calib_data);
}

int8_t get_calibration_data(struct bme280_device *device) {
    int8_t result;

    // Address to the temperature & pressure calibration data.
    uint8_t register_address = 0x88;

    // Array to store the data from within the calibration registers.
    uint8_t reg_data[26] = {0};

    // Read the registers specified.
    read_registers(register_address, reg_data, 26);

    // Assign the various bytes to the bme280 device.
    struct bme280_calibration_data *calib_data = &device->calibration_data;

    calib_data->dig_t1 = BME280_CONCAT_BYTES(reg_data[1], reg_data[0]);
    calib_data->dig_t2 = (int16_t)BME280_CONCAT_BYTES(reg_data[3], reg_data[2]);
    calib_data->dig_t3 = (int16_t)BME280_CONCAT_BYTES(reg_data[5], reg_data[4]);
    calib_data->dig_p1 = BME280_CONCAT_BYTES(reg_data[7], reg_data[6]);
    calib_data->dig_p2 = (int16_t)BME280_CONCAT_BYTES(reg_data[9], reg_data[8]);
    calib_data->dig_p3 = (int16_t)BME280_CONCAT_BYTES(reg_data[11], reg_data[10]);
    calib_data->dig_p4 = (int16_t)BME280_CONCAT_BYTES(reg_data[13], reg_data[12]);
    calib_data->dig_p5 = (int16_t)BME280_CONCAT_BYTES(reg_data[15], reg_data[14]);
    calib_data->dig_p6 = (int16_t)BME280_CONCAT_BYTES(reg_data[17], reg_data[16]);
    calib_data->dig_p7 = (int16_t)BME280_CONCAT_BYTES(reg_data[19], reg_data[18]);
    calib_data->dig_p8 = (int16_t)BME280_CONCAT_BYTES(reg_data[21], reg_data[20]);
    calib_data->dig_p9 = (int16_t)BME280_CONCAT_BYTES(reg_data[23], reg_data[22]);
    calib_data->dig_h1 = reg_data[25];

    // Read the humidity calibration data now!
    register_address = 0xE1;

    uint8_t hum_data[7] = {0};

    read_registers(register_address, hum_data, 7);

    int16_t dig_h4_lsb;
    int16_t dig_h4_msb;
    int16_t dig_h5_lsb;
    int16_t dig_h5_msb;

    calib_data->dig_h2 = (int16_t)BME280_CONCAT_BYTES(hum_data[1], hum_data[0]);
    calib_data->dig_h3 = hum_data[2];
    dig_h4_msb = (int16_t)(int8_t)hum_data[3] * 16;
    dig_h4_lsb = (int16_t)(hum_data[4] & 0x0F);
    calib_data->dig_h4 = dig_h4_msb | dig_h4_lsb;
    dig_h5_msb = (int16_t)(int8_t)hum_data[5] * 16;
    dig_h5_lsb = (int16_t)(hum_data[4] >> 4);
    calib_data->dig_h5 = dig_h5_msb | dig_h5_lsb;
    calib_data->dig_h6 = (int8_t)hum_data[6];

    return result;
}