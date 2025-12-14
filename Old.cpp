// #include <stdio.h>
// #include <vector>
// #include "pico/stdlib.h"
// #include "pico/binary_info.h"
// #include "hardware/spi.h"
// // #include "hardware/i2c.h"
// // #include "hardware/dma.h"
// // #include "hardware/pio.h"
// // #include "hardware/interp.h"
// // #include "hardware/timer.h"
// // #include "hardware/watchdog.h"
// // #include "hardware/clocks.h"
// // #include "hardware/uart.h"

// // SPI Defines
// // We are going to use SPI 0, and allocate it to the following GPIO pins
// // Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
// // #define SPI_PORT spi0
// // #define PIN_MISO 21
// // #define PIN_CS   22
// // #define PIN_SCK  24
// // #define PIN_MOSI 25

// // // Busy (input from SSD1680)
// // #define PIN_BUSY    26
// // // Reset (output to SSD1680)
// // #define PIN_RES     27
// // // D/C (output to SSD1680)
// // #define PIN_DC      29

// #define BYTE_TO_BINARY_PATTERN "%c%c%c%c%c%c%c%c"
// #define BYTE_TO_BINARY(byte)  \
//   ((byte) & 0x80 ? '1' : '0'), \
//   ((byte) & 0x40 ? '1' : '0'), \
//   ((byte) & 0x20 ? '1' : '0'), \
//   ((byte) & 0x10 ? '1' : '0'), \
//   ((byte) & 0x08 ? '1' : '0'), \
//   ((byte) & 0x04 ? '1' : '0'), \
//   ((byte) & 0x02 ? '1' : '0'), \
//   ((byte) & 0x01 ? '1' : '0') 

// // // I2C defines
// // // This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// // // Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
// // #define I2C_PORT i2c0
// // #define I2C_SDA 8
// // #define I2C_SCL 9

// // // Data will be copied from src to dst
// // const char src[] = "Hello, world! (from DMA)";
// // char dst[count_of(src)];

// // #include "blink.pio.h"

// // void blink_pin_forever(PIO pio, uint sm, uint offset, uint pin, uint freq) {
// //     blink_program_init(pio, sm, offset, pin);
// //     pio_sm_set_enabled(pio, sm, true);

// //     printf("Blinking pin %d at %d Hz\n", pin, freq);

// //     // PIO counter program takes 3 more cycles in total than we pass as
// //     // input (wait for n + 1; mov; jmp)
// //     pio->txf[sm] = (125000000 / (2 * freq)) - 3;
// // }


// // int64_t alarm_callback(alarm_id_t id, void *user_data) {
// //     // Put your timeout handler code in here
// //     return 0;
// // }



// // // UART defines
// // // By default the stdout UART is `uart0`, so we will use the second one
// // #define UART_ID uart1
// // #define BAUD_RATE 115200

// // // Use pins 4 and 5 for UART1
// // // Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
// // #define UART_TX_PIN 4
// // #define UART_RX_PIN 5

// // #define SSD1680_DRIVER_CONTROL 0x01
// // #define SSD1680_GATE_VOLTAGE 0x03
// // #define SSD1680_SOURCE_VOLTAGE 0x04
// // #define SSD1680_PROGOTP_INITIAL 0x08
// // #define SSD1680_PROGREG_INITIAL 0x09
// // #define SSD1680_READREG_INITIAL 0x0A
// // #define SSD1680_BOOST_SOFTSTART 0x0C
// // #define SSD1680_DEEP_SLEEP 0x10
// // #define SSD1680_DATA_MODE 0x11
// // #define SSD1680_SW_RESET 0x12
// // #define SSD1680_TEMP_CONTROL 0x18
// // #define SSD1680_TEMP_WRITE 0x1A
// // #define SSD1680_MASTER_ACTIVATE 0x20
// // #define SSD1680_DISP_CTRL1 0x21
// // #define SSD1680_DISP_CTRL2 0x22
// // #define SSD1680_WRITE_RAM1 0x24
// // #define SSD1680_WRITE_RAM2 0x26
// // #define SSD1680_WRITE_VCOM 0x2C
// // #define SSD1680_READ_OTP 0x2D
// // #define SSD1680_READ_STATUS 0x2F
// // #define SSD1680_WRITE_LUT 0x32
// // #define SSD1680_WRITE_BORDER 0x3C
// // #define SSD1680_SET_RAMXPOS 0x44
// // #define SSD1680_SET_RAMYPOS 0x45
// // #define SSD1680_SET_RAMXCOUNT 0x4E
// // #define SSD1680_SET_RAMYCOUNT 0x4F

// #include <cstdint>

// // inline std::uint8_t operator "" _u8(unsigned long long value) {
// //     return static_cast<std::uint8_t>(value);
// // }

// // Set the connected display's chip-select.
// void csSelect() {
//     gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 0); // Active-low.
// }

// void csDeselect() {
//     gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 1); // Active-low; deselect.
// }

// // void dataMode() {
// //     csDeselect();
// //     gpio_put(PIN_DC, 1);
// //     csSelect();
// // }

// // void commandMode() {
// //     csDeselect();
// //     gpio_put(PIN_DC, 0);
// //     csSelect();
// // }

// // // void 

// // // void EPD_command(uint8_t c) {
// // //     // Set up the data-command to low (deselecting chip to pause during change).
// // //     csDeselct();

// // //     // Select the chip for the SPI communication.


// // // }



// // // // Send an EPD command, followed by data.
// // // void EPD_command(uint8_t c, const uint8_t *buffer, uint16_t len) {
// // //     // EPD_command(c, false);
// // //     // EPD_data(buffer, len);
// // // }

// // // Run the specified command, and send the parameters to follow.
// // void runCommand(const uint8_t* command, const uint8_t* parameters, uint16_t len) {
// //     // // Deselect the chip and set the DC chip to 'command' mode.
// //     // gpio_put(PIN_CS, 1);
// //     // gpio_put(PIN_DC, 0);

// //     // // Select the chip once more (to enable interaction).
// //     // gpio_put(PIN_CS, 0);

// //     // Write the command to the chip.
// //     commandMode();
// //     spi_write_blocking(SPI_PORT, command, 1);

// //     // Pass the parameters to the chip.
// //     dataMode();
// //     spi_write_blocking(SPI_PORT, parameters, len);

// //     // csDeselect();

// //     // // Deselect the chip, set the DC node to 'data' mode.
// //     // gpio_put(PIN_CS, 1);
// //     // gpio_put(PIN_DC, 1);

// //     // // Select the chip.
// //     // gpio_put(PIN_CS, 0);

// //     // Write the data to the chip.
// //     // spi_write_blocking(SPI_PORT, &parameters.front(), sizeof(parameters));

// //     // // Deselect the chip once again!
// //     // gpio_put(PIN_CS, 1);
// // }

// // // Wait for the busy signal to end.
// // void busyWait() {
// //     // Wait for a low (0) signal from the busy pin.
// //     while (gpio_get(PIN_BUSY)) {
// //         // Only query every 10ms.
// //         sleep_ms(10);
// //     }
// //     // gpio_get(PIN_BUSY);
// // }

// // void setDataEntryMode(bool incrementX = false, bool incrementY = false, bool moveAddressByY = false) {
// //     // "Data Entry Mode Setting"
// //     const uint8_t cmd {0b00010001};

// //     // Data is the lower 3 bits.
// //     // A2 = moveAddressByY
// //     // A1 = incrementY
// //     // A0 = incrementX
// //     const uint8_t params { 
// //         (0b00000100 & moveAddressByY)   |
// //         (0b00000010 & incrementY)       |
// //         (0b00000001 & incrementX)
// //      };

// //     runCommand(&cmd, &params, 1);
// // }

// // void setBorderWaveformControl() {
// //     // "Border Waveform Control"
// //     const uint8_t cmd {0b00111100};

// //     // Ignore A7:2 for now.
// //     const uint8_t params { 0b00000101};

// //     runCommand(&cmd, &params, 1);
// // }

// // void setVcomRegister() {
// //     const uint8_t cmd { 0x2C };

// //     // TODO Check this out.
// //     // 36 = .... -1.35 voltage? Is it valid between two values?!
// //     const uint8_t params { 0x36 };

// //     runCommand(&cmd, &params, 1);
// // }

// // void softReset() {
// //     const uint8_t cmd {0x12};
// //     const uint8_t params {0x00};

// //     runCommand(&cmd, &params, 1);

// //     busyWait();
// //     sleep_ms(20);
// // }

// // void setGateVoltage() {
// //     const uint8_t cmd {0x03};
// //     const uint8_t params{0x17}; 
    
// //     // VGH = 20V.
// //     runCommand(&cmd, &params, 1);
// // }

// // void setSourceVoltage() {
// //     const uint8_t cmd {0x04};

// //     // TODO what these mean tho
// //     const uint8_t params[] {0x41, 0x00, 0x32};

// //     runCommand(&cmd, params, 3);
// // }

// // void setXRamCount(uint8_t* count) {
// //     const uint8_t cmd {0x4E};
    
// //     runCommand(&cmd, count, 1);
// // }

// // void setYRamCount(const uint8_t* count) {
// //     const uint8_t cmd {0x4F};

// //     runCommand(&cmd, count, 2);
// // }

// // void setRamCounts(uint8_t xCount, uint16_t yCount) {
// //     setXRamCount(&xCount);
// //     // setYRamCount()
// //     const uint8_t yCounts[] { 
// //         yCount & 0x00FF, 
// //         (yCount & 0xFF00) >> 8 
// //     };
// //     setYRamCount(yCounts);
// // }

// // void setXRamPosition(uint8_t xStart, uint8_t xFinal) 
// // {
// //     const uint8_t cmd {0x44};
// //     const uint8_t params[] {xStart, xFinal};

// //     runCommand(&cmd, params, 2);
// // }

// // void setYRamPosition(uint16_t yStart, uint16_t yFinal) {
// //     const uint8_t cmd {0x45};
// //     const uint8_t params[] {
// //         yStart & 0x00FF,
// //         (yStart & 0xFF00) >> 8,
// //         yFinal & 0x00FF,
// //         (yFinal & 0xFF00) >> 8
// //     };

// //     runCommand(&cmd, params, 4);
// // }

// // void setRamPositions(uint8_t xOffset, uint8_t yOffset, uint16_t width, uint16_t height) {
// //     auto xStart = xOffset;
// //     auto xFinal = (height / 8) - 1 + xOffset;

// //     setXRamPosition(xStart, xFinal);

// //     uint16_t yStart = yOffset;
// //     uint16_t yFinal = width + yOffset;

// //     setYRamPosition(yStart, yFinal);
// // }

// // void sendInitialParameters() {
// //     softReset();

// //     // Enter RAM data entry mode. Increment X and Y, and move-by-X.
// //     setDataEntryMode(true, true, false);

// //     // Set the border color and waveform.
// //     setBorderWaveformControl();

// //     // TODO handle voltage for MCU interface.
// //     setVcomRegister();
// //     setGateVoltage();
// //     setSourceVoltage();

// //     setRamCounts(1, 0);

// //     setRamPositions(1, 0, 250, 122);
// // }

// // void hardwareReset() {
// //     // Ask for a hard reset (rather than software).
// //     gpio_put(PIN_RES, 1); // Set it high for a moment.
// //     sleep_ms(10);

// //     // Bring it low and then wait again (for the full reset).
// //     gpio_put(PIN_RES, 0);
// //     sleep_ms(10);

// //     // Bring it back out of reset-mode.
// //     gpio_put(PIN_RES, 1);
// //     sleep_ms(10);
// // }

// // void setupDisplay() {
// //     // TODO
// //     // hardwareReset();
// //     // delay(100);
// //     // busy_wait();

// //     hardwareReset();
// //     sleep_ms(100);
// //     busyWait();

// //     // sendInitialParameters();
// // }

// // void einkTesting() {
// //     // SPI initialisation. This example will use SPI at 1MHz.
// //     spi_init(SPI_PORT, 1000*1000);
// //     gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
// //     // gpio_set_function(PIN_CS,   GPIO_FUNC_SPI);
// //     gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
// //     gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
// //     // gpio_set_function(PIN_RES,  GPIO_FUNC_SPI);
// //     // gpio_set_function(PIN_DC,   GPIO_FUNC_SPI);
// //     // gpio_set_function(PIN_BUSY, GPIO_FUNC_SPI);
    
// //     // Chip select is active-low, so we'll initialise it to a driven-high state
// //     gpio_init(PIN_CS);
// //     gpio_set_dir(PIN_CS, GPIO_OUT);
// //     gpio_put(PIN_CS, 1);

// //     // Reset is active-low.
// //     gpio_init(PIN_RES);
// //     gpio_set_dir(PIN_RES, GPIO_OUT);
// //     gpio_put(PIN_RES, 1);

// //     // TODO Startup the E-Ink screen.
// //     setupDisplay();
// // }

// static void write_register(uint8_t reg, uint8_t data) {
//     uint8_t buf[2];
//     buf[0] = reg & 0x7F; // remove 0x80, as this is a write operation.
//     buf[1] = data;

//     csSelect();
//     spi_write_blocking(spi0, buf, 2);
//     csDeselect();
//     sleep_ms(10);
// }

// static void read_registers(uint8_t reg, uint8_t *buf, uint16_t len) {
//     printf("Reading registers, 0x%x\n", reg);
//     reg |= 0x80;

//     printf("\t0x%x\n", reg);

//     // Select the chip and write the register to the SPI stream.
//     gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 0);
//     sleep_ms(10);

//     int write = spi_write_blocking(spi0, &reg, 1);
//     printf("\tWrote %d bytes.\n", write);
//     sleep_ms(10);

//     // Read the "len" of data at that register into buf.
//     int read = spi_read_blocking(spi0, 0, buf, len);
//     printf("\tRead %d bytes.\n", read);
    
//     // Deselect chip and wait.
//     gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 1);
//     sleep_ms(10);
// }

// static void bme280_read_raw(int32_t *humidity, int32_t *pressure, int32_t *temperature) {
//     // 0xF7 - 0xF9 = pressure.
//     // 0xF7 contains MSB, 19-12
//     // 0xF8 contains middle bits, 11-4
//     // 0xF9 contains lowest bits, 3-0, at 7 6 5 4.
//     uint8_t buffer[8];

//     // 0xFA - 0xFC contains temperature
//     // Same pattern as pressure.
//     // 0xFa = msb, 19-12
//     // 0xFB = middle, 11-4
//     // 0xFC = lowest, 3-0

//     // 0xFD - 0xFE contain humidity
//     // Only two bytes
//     // 0xFD = 15-8
//     // 0xFE = 7-0

//     // read just the first register
//     read_registers(0xF7, buffer, 1);

//     printf(BYTE_TO_BINARY_PATTERN, BYTE_TO_BINARY(buffer[0]));

//     read_registers(0xF8, &buffer[1], 1);
//     printf(BYTE_TO_BINARY_PATTERN, BYTE_TO_BINARY(buffer[1]));

//     // printf("%c%c%c%c%c%c%c%c", BYTE_TO_BINARY(buffer));
//     // printf("%d%d%d%d%d%d%d%d", buffer[0], buffer[1], buffer[2], buffer[3], buffer[4], buffer[5], buffer[6], buffer[7], buffer[8]);

//     uint32_t data_msb, data_lsb, data_xlsb;

//     // Grab the three bytes and move them into positions 19-0.
//     data_msb = (uint32_t)buffer[0] << 12;
//     data_lsb = (uint32_t)buffer[1] << 4;
//     data_xlsb = (uint32_t)buffer[2] >> 4;

//     printf("Pressure bytes are:\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN, 
//         BYTE_TO_BINARY(data_msb), BYTE_TO_BINARY(data_lsb), BYTE_TO_BINARY(data_xlsb));

//     // OR them up into the pressure.
//     *pressure = data_msb | data_lsb | data_xlsb;

//     printf("Pressure is:\n\t%f", pressure);

//     // Grab the three bytes and move them into positions 19-0.
//     data_msb = (uint32_t)buffer[3] << 12;
//     data_lsb = (uint32_t)buffer[4] << 4;
//     data_xlsb = (uint32_t)buffer[5] >> 4;

//     printf("Temperature bytes are:\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN, 
//         BYTE_TO_BINARY(data_msb), BYTE_TO_BINARY(data_lsb), BYTE_TO_BINARY(data_xlsb));

//     *temperature = data_msb | data_lsb | data_xlsb;

//     printf("Temperature is:\n\t%f", temperature);

//     data_msb = (uint32_t)buffer[6] << 8;
//     data_lsb = (uint32_t)buffer[7];

//     printf("Humidity bytes are:\n\t" BYTE_TO_BINARY_PATTERN "\n\t" BYTE_TO_BINARY_PATTERN, 
//         BYTE_TO_BINARY(data_msb), BYTE_TO_BINARY(data_lsb));

//     *humidity = data_msb |data_lsb;

//     printf("Humidity is:\n\t%f", humidity);
    
//     // *pressure = ((uint32_t) buffer[0] << 12) | ((uint32_t) buffer[1] << 4) | (buffer[2] >> 4);
//     // *temperature = ((uint32_t) buffer[3] << 12) | ((uint32_t) buffer[4] << 4) | (buffer[5] >> 4);
//     // *humidity = (uint32_t) buffer[6] << 8 | buffer[7];
// }

// void bmeTesting() {
//     // Temperature / Humidity / Pressure sensor testing.

//     // set up SPI settings and pins.
//     spi_init(spi0, 500 * 1000);

//     // spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
//     // // Rx / MSIO
//     // gpio_set_function(16, GPIO_FUNC_SPI);
//     // // SPI Clock
//     // gpio_set_function(19, GPIO_FUNC_SPI);
//     // // Tx / MOSI
//     // gpio_set_function(20, GPIO_FUNC_SPI);
    
//     // // Chip Select
//     // // This is active-low, so it'll initialized to a high state.
//     // gpio_init(17);
//     // gpio_set_dir(17, GPIO_OUT);
//     // gpio_put(17, 1);

//     // // Make the SPI pin and CS pin available to picotool.
//     // bi_decl(bi_3pins_with_func(16, 19, 20, GPIO_FUNC_SPI));
//     // bi_decl(bi_1pin_with_name(17, "SPI CS"));

//     // // Make the SPI pin and CS pin available to picotool.
//     // bi_decl(bi_3pins_with_func(16, 19, 20, GPIO_FUNC_SPI));
//     // bi_decl(bi_1pin_with_name(17, "SPI CS"));

//     // 21 = Rx (SDO) / MISO
//     // 22 = CSn (CS)
//     // 24 = SCK
//     // 25 = Tx (SDI) / MOSI



//     gpio_set_function(PICO_DEFAULT_SPI_RX_PIN, GPIO_FUNC_SPI);
//     gpio_set_function(PICO_DEFAULT_SPI_SCK_PIN, GPIO_FUNC_SPI);
//     gpio_set_function(PICO_DEFAULT_SPI_TX_PIN, GPIO_FUNC_SPI);
    
//     bi_decl(bi_3pins_with_func(PICO_DEFAULT_SPI_RX_PIN, PICO_DEFAULT_SPI_TX_PIN, PICO_DEFAULT_SPI_SCK_PIN, GPIO_FUNC_SPI));
    
//     gpio_init(PICO_DEFAULT_SPI_CSN_PIN);
//     gpio_set_dir(PICO_DEFAULT_SPI_CSN_PIN, GPIO_OUT);
//     gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 1);

//     bi_decl(bi_1pin_with_name(PICO_DEFAULT_SPI_CSN_PIN, "SPI CS"));


    
//     // See if SPI is working - interrogate the device for its I2C ID number, should be 0x77.
//     uint8_t id;
//     read_registers(0xD0, &id, 1);   // address id is in reg 0xD0.

//     // stdio_put_string("Chip ID is 0x%x\n");

//     printf("Chip ID is 0x%x\n", id);

//     write_register(0xF2, 0x1);  // Humidity oversampling - x1
//     write_register(0xF4, 0x27); // Set restof oversampling and run mode to normal.

    
//     while (1) {
//         int32_t humidity, pressure, temperature;
//         bme280_read_raw(&humidity, &pressure, &temperature);

//         printf("Humidity: %f\nPressure: %f\nTemperature: %f\n", humidity, pressure, temperature);
//         // printf("")
//         // gpio_put(17, 0);

//         sleep_ms(1000);
//     }
// }


// int main()
// {
//     stdio_init_all();

//     // Serial.begin()

//     bmeTesting();

//     // For more examples of SPI use see https://github.com/raspberrypi/pico-examples/tree/master/spi

//     // // I2C Initialisation. Using it at 400Khz.
//     // i2c_init(I2C_PORT, 400*1000);
    
//     // gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
//     // gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
//     // gpio_pull_up(I2C_SDA);
//     // gpio_pull_up(I2C_SCL);
//     // For more examples of I2C use see https://github.com/raspberrypi/pico-examples/tree/master/i2c

//     // // Get a free channel, panic() if there are none
//     // int chan = dma_claim_unused_channel(true);
    
//     // // 8 bit transfers. Both read and write address increment after each
//     // // transfer (each pointing to a location in src or dst respectively).
//     // // No DREQ is selected, so the DMA transfers as fast as it can.
    
//     // dma_channel_config c = dma_channel_get_default_config(chan);
//     // channel_config_set_transfer_data_size(&c, DMA_SIZE_8);
//     // channel_config_set_read_increment(&c, true);
//     // channel_config_set_write_increment(&c, true);
    
//     // dma_channel_configure(
//     //     chan,          // Channel to be configured
//     //     &c,            // The configuration we just created
//     //     dst,           // The initial write address
//     //     src,           // The initial read address
//     //     count_of(src), // Number of transfers; in this case each is 1 byte.
//     //     true           // Start immediately.
//     // );
    
//     // // We could choose to go and do something else whilst the DMA is doing its
//     // // thing. In this case the processor has nothing else to do, so we just
//     // // wait for the DMA to finish.
//     // dma_channel_wait_for_finish_blocking(chan);
    
//     // // The DMA has now copied our text from the transmit buffer (src) to the
//     // // receive buffer (dst), so we can print it out from there.
//     // puts(dst);

//     // // PIO Blinking example
//     // PIO pio = pio0;
//     // uint offset = pio_add_program(pio, &blink_program);
//     // printf("Loaded program at %d\n", offset);
    
//     // #ifdef PICO_DEFAULT_LED_PIN
//     // blink_pin_forever(pio, 0, offset, PICO_DEFAULT_LED_PIN, 3);
//     // #else
//     // blink_pin_forever(pio, 0, offset, 6, 3);
//     // #endif
//     // // For more pio examples see https://github.com/raspberrypi/pico-examples/tree/master/pio

//     // // Interpolator example code
//     // interp_config cfg = interp_default_config();
//     // // Now use the various interpolator library functions for your use case
//     // // e.g. interp_config_clamp(&cfg, true);
//     // //      interp_config_shift(&cfg, 2);
//     // // Then set the config 
//     // interp_set_config(interp0, 0, &cfg);
//     // // For examples of interpolator use see https://github.com/raspberrypi/pico-examples/tree/master/interp

//     // // Timer example code - This example fires off the callback after 2000ms
//     // add_alarm_in_ms(2000, alarm_callback, NULL, false);
//     // // For more examples of timer use see https://github.com/raspberrypi/pico-examples/tree/master/timer

//     // // Watchdog example code
//     // if (watchdog_caused_reboot()) {
//     //     printf("Rebooted by Watchdog!\n");
//     //     // Whatever action you may take if a watchdog caused a reboot
//     // }
    
//     // // Enable the watchdog, requiring the watchdog to be updated every 100ms or the chip will reboot
//     // // second arg is pause on debug which means the watchdog will pause when stepping through code
//     // watchdog_enable(100, 1);
    
//     // // You need to call this function at least more often than the 100ms in the enable call to prevent a reboot
//     // watchdog_update();

//     // printf("System Clock Frequency is %d Hz\n", clock_get_hz(clk_sys));
//     // printf("USB Clock Frequency is %d Hz\n", clock_get_hz(clk_usb));
//     // // For more examples of clocks use see https://github.com/raspberrypi/pico-examples/tree/master/clocks

//     // // Set up our UART
//     // uart_init(UART_ID, BAUD_RATE);
//     // // Set the TX and RX pins by using the function select on the GPIO
//     // // Set datasheet for more information on function select
//     // gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
//     // gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
    
//     // // Use some the various UART functions to send out data
//     // // In a default system, printf will also output via the default UART
    
//     // // Send out a string, with CR/LF conversions
//     // uart_puts(UART_ID, " Hello, UART!\n");
    
//     // // For more examples of UART use see https://github.com/raspberrypi/pico-examples/tree/master/uart

//     // while (true) {
//     //     printf("Hello, world!\n");
//     //     sleep_ms(1000);
//     // }
// }
