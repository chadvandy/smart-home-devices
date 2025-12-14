#pragma once

class SPIDevice {
public:
    SPIDevice(int8_t cspin, uint32_t freq = 1000000
        // TODO BusIOBitOrder
        // uint8_t dataMode = SPI_MODE0, SPIClass *theSPI = &SPI
    );
    
    ~SPIDevice();

    bool begin(void);
    bool read(uint8_t *buffer, size_t len, uint8_t sendValue = 0xFF); // TODO what's the default sendValue mean?
    bool write(const uint8_t *buffer, size_t len,
        const uint8_t *prefix_buffer = nullptr, size_t prefix_len = 0);

    bool write_then_read(const uint8_t *write_buffer, size_t write_len,
                        uint8_t *read_buffer, size_t read_len,
                        uint8_t sendvalue = 0xFF);
    bool write_and_read(uint8_t *buffer, size_t len);

    uint8_t transfer(uint8_t send);
    void transfer(uint8_t *buffer, size_t len);
    void beginTransaction(void);
    void endTransaction(void);
    void beginTransactionWithAssertingCS();
    void endTransactionWithDeassertingCS();

private:
    uint32_t _freq;
    // BusIOBitOrder _dataOrder;
    uint8_t _dataMode;
    void setChipSelect(int value);

    bool m_hasBegun {false};
    int8_t m_csPin {};
    int8_t m_sckPin {};
    int8_t m_mosiPin {};
    int8_t m_misoPin{};
};