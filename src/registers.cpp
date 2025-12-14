
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/spi.h"

#include <stdio.h>
#include <cstdint>

#include "registers.hpp"

// Set the connected display's chip-select.
void csSelect(bool useDefaultInterface) {
    uint clockSelectPin {PICO_DEFAULT_SPI_CSN_PIN};

    if (!useDefaultInterface) {
        clockSelectPin = 4;
    }

    gpio_put(clockSelectPin, 0); // Active-low.
}

void csDeselect(bool useDefaultInterface) {
        uint clockSelectPin {PICO_DEFAULT_SPI_CSN_PIN};

    if (!useDefaultInterface) {
        clockSelectPin = 4;
    }

    gpio_put(clockSelectPin, 1); // Active-low; deselect.
}

void write_register(uint8_t reg, uint8_t data, bool useDefaultInterface) {
    uint8_t buf[2];
    buf[0] = reg & 0x7F; // remove 0x80, as this is a write operation.
    buf[1] = data;

    spi_inst_t* spiInstance {spi0};

    if (!useDefaultInterface) {
        spiInstance = spi1;
    }

    csSelect(useDefaultInterface);
    spi_write_blocking(spiInstance, buf, 2);
    csDeselect(useDefaultInterface);
    sleep_ms(10);
}

void read_registers(uint8_t reg, uint8_t *buf, uint16_t len, bool useDefaultInterface) {
    printf("Reading registers, 0x%x\n", reg);
    reg |= 0x80;

    printf("\t0x%x\n", reg);

    spi_inst_t* spiInstance {spi0};

    csSelect(useDefaultInterface);

    int write = spi_write_blocking(spiInstance, &reg, 1);
    printf("\tWrote %d bytes.\n", write);
    sleep_ms(10);

    // Read the "len" of data at that register into buf.
    int read = spi_read_blocking(spiInstance, 0, buf, len);
    printf("\tRead %d bytes.\n", read);
    
    // Deselect chip and wait.
    csDeselect(useDefaultInterface);
}