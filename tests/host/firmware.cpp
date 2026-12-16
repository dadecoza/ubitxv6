#include "Arduino.h"
#include "EEPROM.h"
#include "SPI.h"
#include "pin_definitions.h"
#include "settings.h"
#include "touch.h"
#include "tuner.h"

#include <cassert>
#include <iostream>

MockSerial Serial;
MockEeprom EEPROM;
MockSpi SPI;
static uint32_t clock_ms = 0;
static uint32_t clocks[3];
static bool tx_pin;
uint32_t millis() { return clock_ms; }
void pinMode(uint8_t, uint8_t) {}
void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin == PIN_TX_RXn) tx_pin = level;
}
void si5351bx_setfreq(uint8_t output, uint32_t frequency) {
  clocks[output] = frequency;
}
void drawTx() {}

using Bytes = std::vector<uint8_t>;
static void send(const Bytes& data, const Bytes& expected) {
  Serial.input.insert(Serial.input.end(), data.begin(), data.end());
  while (!Serial.input.empty()) checkCAT();
  assert(Serial.output == expected);
  Serial.output.clear();
}
static void command(uint8_t opcode, uint8_t reply) {
  send({0, 0, 0, 0, opcode}, {reply});
}
static void testCalibration() {
  std::memset(EEPROM.bytes, 0xFF, sizeof(EEPROM.bytes));
  LoadDefaultSettings();
  LoadSettingsFromEeprom();
  assert(globalSettings.oscillatorCal == 0 && globalSettings.touchSlopeX == 104);
  assert(globalSettings.usbCarrierFreq == 11052000 && EEPROM.writes == 0);
  EEPROM.put(0, int32_t(-199987));
  EEPROM.put(8, uint32_t(11056200));
  EEPROM.put(16, uint32_t(0xFFFFFFFF));
  EEPROM.put(32, int16_t(-110));
  EEPROM.put(36, int16_t(-153));
  EEPROM.put(40, int16_t(3947));
  EEPROM.put(44, int16_t(4065));
  LoadSettingsFromEeprom();
  assert(globalSettings.oscillatorCal == -199987 && globalSettings.usbCarrierFreq == 11056200);
  assert(GetActiveVfoFreq() == 7150000);
  assert(globalSettings.touchSlopeX == -110 && globalSettings.touchSlopeY == -153);
  Point center{2187, 2229};
  assert(scaleTouch(&center) && center.x == 160 && center.y == 120);
  Point outside{4095, 0};
  assert(!scaleTouch(&outside));
  LoadDefaultSettings();
  LoadCalibrationFromEeprom();
  SaveSettingsToEeprom();
  assert(globalSettings.oscillatorCal == -199987 && globalSettings.touchOffsetX == 3947);
  const auto writes = EEPROM.writes;
  SaveSettingsToEeprom();
  assert(writes == EEPROM.writes);
  EEPROM.put(36, int16_t(0));
  LoadDefaultSettings();
  LoadSettingsFromEeprom();
  assert(globalSettings.touchSlopeX == 104 && globalSettings.touchSlopeY == 137);
  globalSettings.touchSlopeX = 0;
  assert(!scaleTouch(&center));
}
static void testCat() {
  LoadDefaultSettings();
  assert(!tx_pin && !globalSettings.txActive);
  command(0xF7, 0xFF);
  const Bytes set40{0x00, 0x70, 0x74, 0, 1};
  send(set40, {0});
  send({0, 0, 0, 0, 3}, {0, 0x70, 0x74, 0, 0});
  send({0, 1, 0, 0, 7}, {0}); // P1 is LSB.
  send({1, 0, 0, 0, 7}, {0}); // USB.
  send({4, 0, 0, 0, 7}, {0xFF});
  assert(GetActiveVfoMode() == VFO_MODE_USB);
  send({0, 0x7A, 0x74, 0, 1}, {0xFF});
  send({0x99, 0x99, 0x99, 0x99, 1}, {0xFF});
  assert(GetActiveVfoFreq() == 7074000);
  clock_ms = UINT32_MAX - 100;
  send({0, 0x70}, {});
  clock_ms += 501;
  send(set40, {0});
  send({0, 0, 0, 0, 0x72}, {0});
  send({1, 0, 0, 0, 8}, {0xFF});
  assert(!tx_pin);
  for (uint8_t digits = 0x60; digits <= 0x69; ++digits) {
    send({0, 0x70, digits, 0, 1}, {0});
    assert(clocks[2] == GetActiveVfoFreq() + 45005000UL);
  }
  send(set40, {0});
  command(0x81, 0);
  assert(GetActiveVfoFreq() == 14150000 && clocks[2] == 59155000);
  command(0x81, 0);
  command(0x02, 0);
  command(0x08, 0);
  assert(tx_pin && GetActiveVfoFreq() == 14150000);
  command(0x08, 0xF0);
  command(0x82, 0xFF);
  command(0x81, 0xFF);
  send(set40, {0xFF});
  command(0x88, 0);
  command(0x88, 0xF0);
  command(0xF7, 0xFF);
  assert(!tx_pin && GetActiveVfoFreq() == 7074000 && clocks[2] == 52079000);
  command(0x82, 0);
  ritEnable(GetActiveVfoFreq());
  setFrequency(7075000);
  command(0x08, 0);
  assert(tx_pin && GetActiveVfoFreq() == 7074000);
  command(0x88, 0);
  assert(!tx_pin && GetActiveVfoFreq() == 7075000 && globalSettings.ritFrequency == 7074000);
  ritDisable();
  startTx(TUNE_SSB); // Physical PTT enters this path.
  command(0x08, 0xF0);
  command(0x88, 0xF0);
  assert(tx_pin && !globalSettings.txCatActive);
  stopTx();
  setFrequency(7250000);
  command(0x08, 0xFF);
  assert(!tx_pin && !globalSettings.txCatActive);
  send(set40, {0});
  clock_ms = UINT32_MAX - 100;
  command(0x08, 0);
  clock_ms += 180000;
  checkCAT();
  assert(!tx_pin && !globalSettings.txCatActive);
  command(0x08, 0xFF);
  command(0x88, 0xF0);
  command(0x08, 0);
  command(0x88, 0);
}
int main() {
  testCalibration();
  testCat();
  std::cout << "Firmware host regressions passed\n";
}
