#pragma once
#include <cstdint>
#include "Arduino.h"
constexpr uint8_t MSBFIRST = 1, SPI_MODE0 = 0;
struct SPISettings {
  SPISettings(uint32_t, uint8_t, uint8_t) {}
};
struct MockSpi {
  bool pressed = false;
  uint16_t x = 1000;
  uint16_t y = 1000;
  void beginTransaction(SPISettings) {}
  void endTransaction() {}
  uint8_t transfer(uint8_t command) {
    if (command & 0x80) {
      switch (command & 0x70) {
        case 0x10: value = x; break;
        case 0x50: value = y; break;
        case 0x30: value = pressed ? 1000 : 0; break;
        case 0x40: value = pressed ? 3000 : 4095; break;
        default: value = 0; break;
      }
      high_byte = true;
      return 0;
    }
    if (high_byte) {
      high_byte = false;
      return value >> 5;
    }
    return (value & 31) << 3;
  }

private:
  bool high_byte = false;
  uint16_t value = 0;
};
extern MockSpi SPI;
