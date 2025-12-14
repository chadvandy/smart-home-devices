// Driver for the SSD1680 ThinkInk e-ink screen.
// Based off of the Adafruit (Arduino) library: https://github.com/adafruit/Adafruit_EPD/blob/master/src/drivers/Adafruit_SSD1680.cpp

#include "SSD1680.hpp"

// TODO what is this?
#define EPD_RAM_BW 0x10
#define EPD_RAM_RED 0x13

#define BUSY_WAIT 500

const uint8_t ssd1680_default_init_code[] {
    SSD1680_SW_RESET, 0,                // Soft reset
    0xFF, 20,                           // Busy-wait
    SSD1680_DATA_MODE, 1, 0x03,         // Ram data entry mode
    SSD1680_WRITE_BORDER, 1, 0x05,      // Border color
    SSD1680_WRITE_VCOM, 1, 0x36,        // VCom Voltage
    SSD1680_GATE_VOLTAGE, 1, 0x17,      // Gate voltage
    SSD1680_SOURCE_VOLTAGE, 3, 0x41, 0x00, 0x32,    // Source voltage.

    SSD1680_SET_RAMXCOUNT, 1, 1,        // ??
    SSD1680_SET_RAMYCOUNT, 2, 0, 0,     // ??
    0xFE                                // ??
};

// Width/Height of the display in pixels.
// All of the rest are the pin locations.
SSD1680::SSD1680(int width, int height, int16_t SID, int16_t SCLK, int16_t DC, int16_t RST, int16_t CS, int16_t SRCS, int16_t MISO, int16_t BUSY)
{
    // Ensure height is divisible by 8.
    if ((height % 8) != 0) {
        // TODO Why is this going *bigger* instead of smaller?
        height += 8 - (height % 8);
    }
}
