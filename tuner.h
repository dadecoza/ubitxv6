#pragma once

#include "settings.h"
#include "si5351.h"

constexpr uint32_t MIN_DIAL_HZ = SI5351_MIN_FREQUENCY_HZ;
// HF Signals specifies 0.5–30 MHz receive coverage for the V6.
constexpr uint32_t MAX_DIAL_HZ = 30000000UL;

void setFrequency(const unsigned long freq, const bool transmit = false);
void startTx(TuningMode_e tx_mode);
void stopTx();
void ritEnable(unsigned long f);
void ritDisable();
void checkCAT();
void checkPTT();
void cwKeyer(void);
void switchVFO(Vfo_e vfoSelect);

void tuneWithAutoSideband(uint32_t frequency);
