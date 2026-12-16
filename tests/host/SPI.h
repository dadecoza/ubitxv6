#pragma once
#include <cstdint>
#include "Arduino.h"
constexpr uint8_t MSBFIRST = 1, SPI_MODE0 = 0;
struct SPISettings {
  SPISettings(uint32_t, uint8_t, uint8_t) {}
};
struct MockSpi {
  void beginTransaction(SPISettings) {}
  void endTransaction() {}
  uint8_t transfer(uint8_t) { return 0; }
};
extern MockSpi SPI;
