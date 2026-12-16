#include "menu_main_buttons.h"

#include <avr/pgmspace.h>
#include <string.h>
#include <WString.h>//F()

#include "bands.h"
#include "button.h"
#include "callsign.h"
#include "color_theme.h"
#include "menu_main.h"
#include "menu_numpad.h"
#include "menu_quicklist.h"
#include "morse.h"
#include "nano_gui.h"
#include "scratch_space.h"
#include "settings.h"
#include "setup.h"
#include "tuner.h"
#include "utils.h"
#include "version.h"

constexpr uint8_t LAYOUT_VFO_LABEL_X = 6;
constexpr uint8_t LAYOUT_VFO_LABEL_Y = 25;
constexpr uint16_t LAYOUT_VFO_LABEL_WIDTH = 308;
constexpr uint8_t LAYOUT_VFO_LABEL_HEIGHT = 42;
constexpr uint8_t LAYOUT_VFO_PITCH_Y = 46;

constexpr uint8_t LAYOUT_BUTTON_X = 6;
constexpr uint8_t LAYOUT_BUTTON_Y = 118;
constexpr uint8_t LAYOUT_BUTTON_WIDTH = 60;
constexpr uint8_t LAYOUT_BUTTON_HEIGHT = 36;
constexpr uint8_t LAYOUT_BUTTON_PITCH_X = 62;
constexpr uint8_t LAYOUT_BUTTON_PITCH_Y = 39;

void drawTx()
{
  const bool tx = globalSettings.txActive;
  const bool secondary = rootMenu->active_submenu != nullptr;
  const uint8_t y = secondary ? 47 : 2;
  displayFillrect(259, y, 55, 19, tx ? COLOR_TRANSMIT :
                  secondary ? COLOR_BACKGROUND : COLOR_INACTIVE_VFO_BACKGROUND);
  if (tx || !secondary) {
    strncpy_P(b, tx ? PSTR("TX") : PSTR("RX"), 3);
    // Match the preview’s optical centering for the two status glyphs.
    displayLabel(b, 260, y, 55, 19, tx ? COLOR_TEXT : COLOR_VERSION_TEXT);
  }
}

void drawHeader()
{
  strncpy_P(b, CALLSIGN_STRING, sizeof(b));
  displayLabel(b, 8, 1, 0, 20, COLOR_TEXT);
  strncpy_P(b, VERSION_STRING, sizeof(b));
  displayLabel(b, 83, 1, 0, 20, COLOR_VERSION_TEXT);
  drawTx();
}

ButtonStatus_e bsVfoA();
void osVfoA();
constexpr Button bVfoA PROGMEM = {
  LAYOUT_VFO_LABEL_X,
  LAYOUT_VFO_LABEL_Y,
  LAYOUT_VFO_LABEL_WIDTH,
  LAYOUT_VFO_LABEL_HEIGHT,
  nullptr,
  nullptr,
  bsVfoA,
  osVfoA,
  'A'
};

ButtonStatus_e bsVfoB();
void osVfoB();
constexpr Button bVfoB PROGMEM = {
  LAYOUT_VFO_LABEL_X,
  LAYOUT_VFO_LABEL_Y + LAYOUT_VFO_PITCH_Y,
  LAYOUT_VFO_LABEL_WIDTH,
  LAYOUT_VFO_LABEL_HEIGHT,
  nullptr,
  nullptr,
  bsVfoB,
  osVfoB,
  'B'
};

constexpr char txtRit [] PROGMEM = "RIT";
ButtonStatus_e bsRit();
void osRit();
constexpr Button bRit PROGMEM = {
  LAYOUT_BUTTON_X + 0*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 0*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtRit,
  nullptr,
  bsRit,
  osRit,
  'R'
};

constexpr char txtUsb [] PROGMEM = "USB";
ButtonStatus_e bsUsb();
void osUsb();
constexpr Button bUsb PROGMEM = {
  LAYOUT_BUTTON_X + 1*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 0*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtUsb,
  nullptr,
  bsUsb,
  osUsb,
  'U'
};

constexpr char txtLsb [] PROGMEM = "LSB";
ButtonStatus_e bsLsb();
void osLsb();
constexpr Button bLsb PROGMEM = {
  LAYOUT_BUTTON_X + 2*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 0*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtLsb,
  nullptr,
  bsLsb,
  osLsb,
  'L'
};

constexpr char txtCw [] PROGMEM = "CW";
ButtonStatus_e bsCw();
void osCw();
constexpr Button bCw PROGMEM = {
  LAYOUT_BUTTON_X + 3*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 0*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtCw,
  nullptr,
  bsCw,
  osCw,
  'C'
};

constexpr char txtSpl [] PROGMEM = "SPL";
ButtonStatus_e bsSpl();
void osSpl();
constexpr Button bSpl PROGMEM = {
  LAYOUT_BUTTON_X + 4*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 0*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtSpl,
  nullptr,
  bsSpl,
  osSpl,
  'S'
};

constexpr char txt80 [] PROGMEM = "80";
ButtonStatus_e bs80();
void os80();
constexpr Button b80 PROGMEM = {
  LAYOUT_BUTTON_X + 0*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 1*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt80,
  nullptr,
  bs80,
  os80,
  '8'
};

constexpr char txt40 [] PROGMEM = "40";
ButtonStatus_e bs40();
void os40();
constexpr Button b40 PROGMEM = {
  LAYOUT_BUTTON_X + 1*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 1*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt40,
  nullptr,
  bs40,
  os40,
  '4'
};

constexpr char txt30 [] PROGMEM = "30";
ButtonStatus_e bs30();
void os30();
constexpr Button b30 PROGMEM = {
  LAYOUT_BUTTON_X + 2*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 1*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt30,
  nullptr,
  bs30,
  os30,
  '3'
};

constexpr char txt20 [] PROGMEM = "20";
ButtonStatus_e bs20();
void os20();
constexpr Button b20 PROGMEM = {
  LAYOUT_BUTTON_X + 3*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 1*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt20,
  nullptr,
  bs20,
  os20,
  '2'
};

constexpr char txt17 [] PROGMEM = "17";
ButtonStatus_e bs17();
void os17();
constexpr Button b17 PROGMEM = {
  LAYOUT_BUTTON_X + 4*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 1*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt17,
  nullptr,
  bs17,
  os17,
  '7'
};

constexpr char txt15 [] PROGMEM = "15";
ButtonStatus_e bs15();
void os15();
constexpr Button b15 PROGMEM = {
  LAYOUT_BUTTON_X + 0*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 2*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt15,
  nullptr,
  bs15,
  os15,
  '5'
};

constexpr char txt10 [] PROGMEM = "10";
ButtonStatus_e bs10();
void os10();
constexpr Button b10 PROGMEM = {
  LAYOUT_BUTTON_X + 1*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 2*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txt10,
  nullptr,
  bs10,
  os10,
  '1'
};

constexpr char txtQuickList [] PROGMEM = "\x83";//star icon
ButtonStatus_e bsIgnore();
void osQuickList();
constexpr Button bQuickList PROGMEM = {
  LAYOUT_BUTTON_X + 2*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 2*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtQuickList,
  nullptr,
  bsIgnore,
  osQuickList,
  'Q'
};

constexpr char txtMenu [] PROGMEM = "\x7F";//gear icon
ButtonStatus_e bsIgnore();
void osMenu();
constexpr Button bMenu PROGMEM = {
  LAYOUT_BUTTON_X + 3*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 2*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtMenu,
  nullptr,
  bsIgnore,
  osMenu,
  'M'
};

constexpr char txtNumpad [] PROGMEM = "\x82";//numpad icon
ButtonStatus_e bsIgnore();
void osNumpad();
constexpr Button bNumpad PROGMEM = {
  LAYOUT_BUTTON_X + 4*LAYOUT_BUTTON_PITCH_X,
  LAYOUT_BUTTON_Y + 2*LAYOUT_BUTTON_PITCH_Y,
  LAYOUT_BUTTON_WIDTH,
  LAYOUT_BUTTON_HEIGHT,
  txtNumpad,
  nullptr,
  bsIgnore,
  osNumpad,
  'F'
};

const Button* const mainMenuButtons [] PROGMEM = {
  &bVfoA,                                &bVfoB,

   &bRit, &bUsb, &bLsb,          &bCw,    &bSpl,
    &b80,  &b40,  &b30,          &b20,     &b17,
    &b15,  &b10, &bQuickList,  &bMenu, &bNumpad
};

const uint8_t MAIN_MENU_NUM_BUTTONS = sizeof(mainMenuButtons) / sizeof(mainMenuButtons[0]);

void updateBandButtons(const uint32_t old_freq)
{
  const Button* band_buttons[] = {&b80,&b40,&b30,&b20,&b17,&b15,&b10};
  const uint8_t bands [] =       {  80,  40,  30,  20,  17,  15,  10};
  const uint32_t curr_freq = GetActiveVfoFreq();

  Button button;
  for(uint8_t i = 0; i < sizeof(bands)/sizeof(bands[0]); ++i){
    if(isFreqInBand(old_freq,bands[i]) != isFreqInBand(curr_freq,bands[i])){
      extractAndDrawButton(&button,band_buttons[i]);
      morseBool(ButtonStatus_e::Active == button.status());
    }
  }
}

void drawVfoDigits(Vfo_e vfo, uint32_t frequency, uint32_t previous, bool repaint)
{
  const bool active = vfo == globalSettings.activeVfo;
  const uint8_t top = LAYOUT_VFO_LABEL_Y + vfo * LAYOUT_VFO_PITCH_Y;
  const uint16_t fg = active ? COLOR_TEXT : COLOR_VERSION_TEXT;
  const uint16_t bg = active ? COLOR_ACTIVE_VFO_BACKGROUND : COLOR_INACTIVE_VFO_BACKGROUND;
  const uint8_t baseline = top + 31;
  if (repaint) {
    const uint16_t accent = active ? COLOR_ACTIVE_BACKGROUND : COLOR_INACTIVE_BORDER;
    displayFillrect(6, top, 308, 42, bg);
    displayFillrect(6, top, 3, 42, accent);
    const bool rit = active && globalSettings.ritOn;
    strncpy_P(b, PSTR("VFO A TX"), 9);
    b[4] += vfo;
    if (!rit) {
      b[5] = '\0';
      if (globalSettings.splitOn) {
        b[5] = ' ';
        b[6] = active ? 'R' : 'T';
        b[7] = '\0';
      }
    }
    // FreeSans starts the visible V one pixel inside its metrics.
    displayLabel(b, 15, top + (rit ? 1 : 2), 0, rit ? 19 : 38, active ? accent : fg);
    if (rit) {
      formatFreq(globalSettings.ritFrequency, b, 11);
      displayLabel(b, 16, top + 21, 0, 18, COLOR_VERSION_TEXT);
    }
  }

  char next[11], old[11];
  formatFreq(frequency, next, sizeof(next), 10);
  if (!repaint) {
    formatFreq(previous, old, sizeof(old), 10);
  }
  uint16_t x = 126;
  for (uint8_t i = 0; i < 10; ++i) {
    const uint8_t width = i == 2 || i == 6 ? 8 : 20;
    if (repaint || next[i] != old[i]) {
      if (!repaint) {
        displayFillrect(x, baseline - 24, width, 26, bg);
      }
      if (uint8_t(next[i]) < 0x7F) {
        displayDigit(x, baseline, next[i], fg);
      }
    }
    x += width;
  }
}

ButtonStatus_e bsVfo(const Vfo_e vfo){
  return (vfo == globalSettings.activeVfo) ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}

void osVfo(const Vfo_e vfo){
  switchVFO(vfo);
  SaveSettingsToEeprom();
  ltoa(GetActiveVfoFreq(),b,10);
  morseText(b);
}

ButtonStatus_e bsVfoA(){
  return bsVfo(Vfo_e::VFO_A);
}
void osVfoA(){
  osVfo(Vfo_e::VFO_A);
}

ButtonStatus_e bsVfoB(){
  return bsVfo(Vfo_e::VFO_B);
}
void osVfoB(){
  osVfo(Vfo_e::VFO_B);
}

ButtonStatus_e bsRit(){
  return globalSettings.ritOn ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}
void osRit(){
  if (globalSettings.ritOn) {
    ritDisable();
  } else {
    ritEnable(GetActiveVfoFreq());
  }
}

void updateSidebandButtons()
{
  Button button;
  extractAndDrawButton(&button,&bUsb);
  extractAndDrawButton(&button,&bLsb);
}

void osSidebandMode(VfoMode_e mode){
  SetActiveVfoMode(mode);
  setFrequency(GetActiveVfoFreq());
  SaveSettingsToEeprom();
}

ButtonStatus_e bsUsb(){
  return (VfoMode_e::VFO_MODE_USB == GetActiveVfoMode()) ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}

void osUsb(){
  osSidebandMode(VfoMode_e::VFO_MODE_USB);
}

ButtonStatus_e bsLsb(){
  return (VfoMode_e::VFO_MODE_LSB == GetActiveVfoMode()) ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}

void osLsb(){
  osSidebandMode(VfoMode_e::VFO_MODE_LSB);
}

ButtonStatus_e bsCw(){
  return (TuningMode_e::TUNE_CW == globalSettings.tuningMode) ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}

void osCw(){
  if(TuningMode_e::TUNE_CW != globalSettings.tuningMode){
    globalSettings.tuningMode = TuningMode_e::TUNE_CW;
  }
  else{
    globalSettings.tuningMode = TuningMode_e::TUNE_SSB;
  }

  setFrequency(GetActiveVfoFreq());

}

ButtonStatus_e bsSpl(){
  return globalSettings.splitOn ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}

void osSpl(){
  globalSettings.splitOn = !globalSettings.splitOn;
}

ButtonStatus_e bsBand(const uint8_t band){
  return isFreqInBand(GetActiveVfoFreq(),band) ? ButtonStatus_e::Active : ButtonStatus_e::Inactive;
}

void osBand(const uint8_t band){
  tuneWithAutoSideband(getFreqInBand(GetActiveVfoFreq(), band));
}

ButtonStatus_e bs80(){
  return bsBand(80);
}

void os80(){
  osBand(80);
}

ButtonStatus_e bs40(){
  return bsBand(40);
}

void os40(){
  osBand(40);
}

ButtonStatus_e bs30(){
  return bsBand(30);
}

void os30(){
  osBand(30);
}

ButtonStatus_e bs20(){
  return bsBand(20);
}

void os20(){
  osBand(20);
}

ButtonStatus_e bs17(){
  return bsBand(17);
}

void os17(){
  osBand(17);
}

ButtonStatus_e bs15(){
  return bsBand(15);
}

void os15(){
  osBand(15);
}

ButtonStatus_e bs10(){
  return bsBand(10);
}

void os10(){
  osBand(10);
}

ButtonStatus_e bsIgnore(){
  return ButtonStatus_e::Stateless;
}

void osQuickList(){
  enterSubmenu(quickListMenu);
}

void osMenu(){
  enterSubmenu(setupMenu);
}

void osNumpad(){
  enterSubmenu(numpadMenu);
}
