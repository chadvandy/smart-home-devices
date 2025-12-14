#include <stdio.h>
#include <vector>
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/spi.h"

#include <cstdint>

#include "registers.hpp"
#include "ambient_sensor.hpp"

void bmeTesting() {
    // Temperature / Humidity / Pressure sensor testing.

    // set up SPI settings and pins.
    spi_init(spi0, 500 * 1000);


    gpio_set_function(PICO_DEFAULT_SPI_RX_PIN, GPIO_FUNC_SPI);
    gpio_set_function(PICO_DEFAULT_SPI_SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(PICO_DEFAULT_SPI_TX_PIN, GPIO_FUNC_SPI);
    
    bi_decl(bi_3pins_with_func(PICO_DEFAULT_SPI_RX_PIN, PICO_DEFAULT_SPI_TX_PIN, PICO_DEFAULT_SPI_SCK_PIN, GPIO_FUNC_SPI));
    
    gpio_init(PICO_DEFAULT_SPI_CSN_PIN);
    gpio_set_dir(PICO_DEFAULT_SPI_CSN_PIN, GPIO_OUT);
    gpio_put(PICO_DEFAULT_SPI_CSN_PIN, 1);

    bi_decl(bi_1pin_with_name(PICO_DEFAULT_SPI_CSN_PIN, "SPI CS"));

    write_register(0xF2, 0x1);  // Humidity oversampling - x1
    write_register(0xF4, 0x27); // Set restof oversampling and run mode to normal.

    bme280_device device {};
    // See if SPI is working - interrogate the device for its I2C ID number, should be 0x77.
    uint8_t id;
    read_registers(0xD0, &id, 1);   // address id is in reg 0xD0.

    device.chip_id = id;

    get_calibration_data(&device);

    bme280_raw_data raw_data{};
    bme280_data data{};
    
    while (1) {
        printf("=============\n");

        // stdio_put_string("Chip ID is 0x%x\n");

        printf("Chip ID is 0x%x\n", device.chip_id);

        // Get the sensor data from the chip.
        parse_sensor_data(&raw_data);
        printf("\t=== Raw Data ===\n\t\tHumidity:\t%u\n\t\tTemperature:\t%u\n\t\tPressure:\t%u\n", raw_data.humidity, raw_data.temperature, raw_data.pressure);

        // Compensate the data.
        bme280_compensate_data(&raw_data, &data, &device.calibration_data);

        printf("\t=== Calibrated Data ===\n");
        
        printf("\t\tHumidity:\t%lu %%RH\n", (long unsigned int)data.humidity);
        printf("\t\tPressure:\t%lu Pa\n",  (long unsigned int)data.pressure);
        printf("\t\tTemperature:\t%ld C*", (long int)data.temperature);

        // int32_t humidity, pressure, temperature;
        // bme280_read_raw(&humidity, &pressure, &temperature);

        // printf("Humidity: %f\nPressure: %f\nTemperature: %f\n", humidity, pressure, temperature);

        sleep_ms(1000);
    }
}

void einkTesting() {
    // SPI1 =
    // GP8 = MISO / Rx
    // GP9 = CSn / ECS
    // GP10 = SCK
    // GP11 = MOSI / Tx
    
    // D/C = GP7
    // RST = GP6
    // BUSY = GP5

    // spi1 initialization.
    // set up SPI settings and pins.
    spi_init(spi1, 500 * 1000);

    // Core SPI pins.
    uint spiRx {11};     // MOSI
    uint spiTx {8};     // MISO
    uint spiSck {10};   // SCK
    uint spiCsn {9 };   // Csn

    gpio_set_function(spiRx, GPIO_FUNC_SPI);
    gpio_set_function(spiTx, GPIO_FUNC_SPI);
    gpio_set_function(spiSck, GPIO_FUNC_SPI);
    gpio_set_function(spiCsn, GPIO_FUNC_SPI);
    
    bi_decl(bi_4pins_with_func(spiRx, spiTx, spiSck, spiCsn, GPIO_FUNC_SPI));

    bi_decl(bi_1pin_with_name(spiCsn, "SPI1 CS"));
    
    uint einkReset {6}; // RST
    uint einkBusy {5};  // BUSY
    uint einkDC {7};    // Data/Command
    
    gpio_init(einkReset);
    gpio_set_dir(einkReset, GPIO_OUT);
    gpio_put(einkReset, 1);     // Active-low.

    gpio_init(einkBusy);
    gpio_set_dir(einkBusy, GPIO_IN);

    gpio_init(einkDC);
    gpio_set_dir(einkDC, GPIO_OUT);
    gpio_put(einkDC, 0);        // 0 = Command, 1 = Data.

    // Starting sequence:
    // 1) Power On.
    // Supply VCI
    // Wait >= 10ms.
    
    // Nothing probably needed here...

    // 2) Set Initial Configuration.
    // Define SPI interface to communicate w/ MCU.
    // HW Reset.
    // "RST" pin set to active low.
    // SW Reset (0x12 command).
    // Wait >= 10ms.

    // Set the RST pin to low.
    gpio_put(einkReset, 0);

    // Wait a lil bit
    sleep_ms(10);

    // Set the RST back to high to end the hardware reset.
    gpio_put(einkReset, 1);
    sleep_ms(10);

    // Send the software reset w/ command 0x12.
    gpio_put(spiCsn, 0);  // Select this chip to read anything on the bus.
    
    uint8_t data {0x12};
    spi_write_blocking(spi1, &data, 1);

    gpio_put(spiCsn, 1);

    bool isBusy {gpio_get(einkBusy)};

    printf("Eink is busy: %d", isBusy);

    sleep_ms(10);

    // 3) Set Initialization Code.
    // Set gate driver output (cmd 0x01)
    // Set display RAM size (cmd 0x11, 0x44, & 0x45).
    // Set panel border (cmd 0x3C).

    // Set driver output configuration.
    gpio_put(spiCsn, 0); // Select chip.

    uint8_t driverOutput {0x01};

    // Set the command 0x01, "Driver Output Control."
    spi_write_blocking(spi1, &driverOutput, 1);

    // Pull up the D/C chip to send data.
    gpio_put(einkDC, 1);
    
    // Write the data for this command
    // WIDTH - 1
    // (WIDTH - 1) >> 8
    // 0x00
    uint8_t driverOutputData[] { 250-1, (250-1)>>8, 0x00};
    spi_write_blocking(spi1, driverOutputData, 3);

    // gpio_put(spiCsn, 1);    // Deselect chip.
    gpio_put(einkDC, 0);    // Return to command mode.

    // Set data mode.
    uint8_t dataModeCommand {0x11};
    spi_write_blocking(spi1, &dataModeCommand, 1);
    gpio_put(einkDC, 1);

    // 0x03 (y-increment, x-increment)
    uint8_t dataModeData {0x03};
    spi_write_blocking(spi1, &dataModeData, 1);
    
    // Set display RAM x-size.
    uint8_t xRamCommand {0x44};
    gpio_put(einkDC, 0);
    spi_write_blocking(spi1, &xRamCommand, 1);

    // TODO set to be an offset of the actual range of the screen.
    uint8_t xRamData[] {0x01, 0xF0};
    gpio_put(einkDC, 1);
    spi_write_blocking(spi1, xRamData, 2);
    
    // Set display RAM y-size.
    uint8_t yRamCommand {0x45};
    gpio_put(einkDC, 0);
    spi_write_blocking(spi1, &yRamCommand, 1);

    // 0x00
    uint8_t yRamData[] {0x01, 120};
    gpio_put(einkDC, 1);
    spi_write_blocking(spi1, yRamData, 2);

    // Set border info.
    uint8_t borderCommand {0x3C};
    gpio_put(einkDC, 0);
    spi_write_blocking(spi1, &borderCommand, 1);

    // 0x05
    // 00000101
    // LUT1
    // GS Transition = Follow LUT
    uint8_t borderData[] {0x05};
    gpio_put(einkDC, 1);
    spi_write_blocking(spi1, borderData, 1);

    // Set the screen's image to a waveform LUT based on the
    // current temperature (I think????)
    while (true) {
        gpio_put(spiCsn, 0);

        // Set the temperature sensor.
        uint8_t tempSensorCommand{0x18};
        gpio_put(einkDC, 0);
        spi_write_blocking(spi1, &tempSensorCommand, 1);

        // Will be using internal temperature sensor for now.
        // TODO attach external temp sensor.
        uint8_t tempSensorData[] {0x80};
        gpio_put(einkDC, 1);
        spi_write_blocking(spi1, tempSensorData, 1);

        uint8_t displayUpdateControlCommand {0x22};
        gpio_put(einkDC, 0);
        spi_write_blocking(spi1, &displayUpdateControlCommand, 1);

        uint8_t displayUpdateControlData[] {0xFF};
        gpio_put(einkDC, 1);
        spi_write_blocking(spi1, displayUpdateControlData, 1);

        uint8_t masterActivationCommand {0x20};
        gpio_put(einkDC, 0);
        spi_write_blocking(spi1, &masterActivationCommand, 1);

        gpio_put(spiCsn, 1);

        // wait for BUSY to hit low.
        bool isBusy {true};
        while (isBusy) {
            // if (gpio_get())
            isBusy = gpio_get(einkBusy);
            sleep_ms(20);
        }

        // Wait for a minute to refresh the screen again.
        sleep_ms(1000);
    }
}

void buttonTesting() {
    // Button connected to GP15.
    // The GP15 pin will be used to read when the button is being pressed.
    uint btnPin {15};
    gpio_init(btnPin);
    gpio_set_dir(btnPin, GPIO_IN);

    bool isPressed {false};
    bool pinState {gpio_get(btnPin)};

    while(true) {
        pinState = gpio_get(btnPin);
        if (pinState != isPressed) {
            printf("Button state changed! Button is pressed: %d\n", pinState);
            
            // Set the flag to the pin's current state.
            isPressed = pinState;

            // TODO Send a message over homeassistant.
        }

        // printf("Button state is %d", isPressed);
        sleep_ms(500);
    }
}


int main()
{
    stdio_init_all();

    // Serial.begin()

    // TODO einkTesting
    // einkTesting();

    buttonTesting();

    // bmeTesting();
}
