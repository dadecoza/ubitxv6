#pragma once
#include <cstdint>
#include <cstring>

struct MockEeprom {
  uint8_t bytes[1024];
  unsigned writes = 0;
  uint8_t read(uint16_t address) { return bytes[address]; }
  template<class T> void get(uint16_t address, T& value) {
    std::memcpy(&value, bytes + address, sizeof(value));
  }
  template<class T> void put(uint16_t address, const T& value) {
    const auto* data = reinterpret_cast<const uint8_t*>(&value);
    for (size_t i = 0; i < sizeof(value); ++i) {
      if (bytes[address + i] != data[i]) {
        bytes[address + i] = data[i];
        ++writes;
      }
    }
  }
};
extern MockEeprom EEPROM;
