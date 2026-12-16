#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <vector>

constexpr uint8_t A0=14, A1=15, A2=16, A3=17, A6=20, A7=21;
constexpr uint8_t LOW=0, HIGH=1, OUTPUT=1;
using std::size_t;
uint32_t millis();
int digitalRead(uint8_t pin);
void digitalWrite(uint8_t pin, uint8_t level);
void pinMode(uint8_t pin, uint8_t mode);

struct MockSerial {
  std::deque<uint8_t> input;
  std::vector<uint8_t> output;
  int read() {
    if (input.empty()) return -1;
    const auto value = input.front();
    input.pop_front();
    return value;
  }
  void write(const uint8_t* data, size_t length) {
    output.insert(output.end(), data, data + length);
  }
};
extern MockSerial Serial;
