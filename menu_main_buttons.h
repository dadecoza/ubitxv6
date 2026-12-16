#pragma once

#include <stdint.h>

#include "button.h"
#include "settings.h"

extern const Button* const mainMenuButtons[];
extern const uint8_t MAIN_MENU_NUM_BUTTONS;

void drawVfoDigits(Vfo_e vfo, uint32_t frequency, uint32_t previous, bool full, bool repaint);
void drawRitFrequency();
extern const Button bRit;
extern const Button bCw;
extern const Button bSpl;
void updateBandButtons(const uint32_t old_freq);
void updateSidebandButtons();
void drawTx();
void drawVersion();
void drawCallsign();
