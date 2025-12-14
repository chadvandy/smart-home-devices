#pragma once

void write_register(uint8_t reg, uint8_t data, bool useDefaultInterface = true);
void read_registers(uint8_t reg, uint8_t *buffer, uint16_t length, bool useDefaultInterface = true);

void csSelect(bool useDefaultInterface = true);
void csDeselect(bool useDefaultInterface = true);