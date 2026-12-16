#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <initializer_list>
#include <iostream>
#include <string>

#include <avr/pgmspace.h>
#include "PDQ_MinLib/gfxfont.h"
#include "PDQ_MinLib/FreeSansBold9pt7b.h"
#include "color_theme.h"
#include "EEPROM.h"
#include "menu_quicklist.h"
#include "menu_numpad.h"
#include "setup.h"
#include "menu_main.h"
#include "menu_main_buttons.h"
#include "menu_utils.h"
#include "nano_gui.h"

MockEeprom EEPROM;
char b[128];
char c[30];
static Menu_t menu{};
Menu_t* const rootMenu = &menu;
Menu_t* const numpadMenu = &menu;
Menu_t* const quickListMenu = &menu;
Menu_t* const setupMenu = &menu;
void enterSubmenu(Menu_t*) {}
void morseBool(bool) {}
void morseText(const char*, uint16_t) {}
void morseLetter(char, uint16_t) {}
void ritEnable(unsigned long) {}
void ritDisable() {}
void switchVFO(Vfo_e) {}
void tuneWithAutoSideband(uint32_t) {}
void setFrequency(unsigned long, bool) {}

static std::array<uint16_t, 320 * 240> pixels;
static unsigned fills, borders;

static void pixel(unsigned x, unsigned y, uint16_t color) {
  assert(x < 320 && y < 240);
  pixels[y * 320 + x] = color;
}

void displayFillrect(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color) {
  ++fills;
  for (unsigned row = y; row < y + h; ++row) {
    for (unsigned col = x; col < x + w; ++col) pixel(col, row, color);
  }
}

void displayRect(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color) {
  ++borders;
  for (unsigned row = y; row < y + h; ++row) {
    pixel(x, row, color);
    pixel(x + w - 1, row, color);
  }
  for (unsigned col = x; col < x + w; ++col) {
    pixel(col, y, color);
    pixel(col, y + h - 1, color);
  }
}

static const GFXglyph& fontGlyph(unsigned char c) {
  assert(c >= 0x20 && c <= 0x83);
  return FreeSansBold9pt7bGlyphs[c - 0x20];
}

static void drawGlyph(int16_t x, int16_t y, unsigned char c, uint16_t color, int scale) {
  const auto& glyph = fontGlyph(c);
  assert(glyph.bitmapOffset < 0x8000);
  for (unsigned row = 0; row < glyph.height; ++row) {
    for (unsigned col = 0; col < glyph.width; ++col) {
      const unsigned bit = row * glyph.width + col;
      const uint8_t data = FreeSansBold9pt7bBitmaps[glyph.bitmapOffset + bit / 8];
      if (data & (0x80 >> (bit % 8))) {
        for (int dy = 0; dy < scale; ++dy) {
          for (int dx = 0; dx < scale; ++dx) {
            pixel(x + (glyph.xOffset + col) * scale + dx, y + (glyph.yOffset + row) * scale + dy, color);
          }
        }
      }
    }
  }
}

void displayDigit(int16_t x, int16_t y, unsigned char c, uint16_t color) {
  drawGlyph(x, y, c, color, 2);
}

void displayLabel(const char* text, int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) {
  int left = 320, right = 0, top = 240, bottom = 0, pen = 0;
  for (auto cp = text; *cp; ++cp) {
    const auto& g = fontGlyph(*cp);
    left = std::min(left, pen + g.xOffset);
    right = std::max(right, pen + g.xOffset + g.width);
    top = std::min(top, int(g.yOffset));
    bottom = std::max(bottom, g.yOffset + g.height);
    pen += g.xAdvance;
  }
  assert(h >= bottom - top && (!w || w >= right - left));
  x += (w ? (w - (right - left)) / 2 : 0) - left;
  y += (h - (bottom - top)) / 2 - top;
  for (; *text; ++text) {
    drawGlyph(x, y, *text, color, 1);
    x += fontGlyph(*text).xAdvance;
  }
}

static void render() {
  pixels.fill(COLOR_BACKGROUND);
  drawVfoDigits(VFO_A, globalSettings.vfoA.frequency, 0, true);
  drawVfoDigits(VFO_B, globalSettings.vfoB.frequency, 0, true);
  for (unsigned i = 2; i < MAIN_MENU_NUM_BUTTONS; ++i) {
    Button button;
    extractAndDrawButton(&button, mainMenuButtons[i]);
  }
  drawHeader();
}

static void dump(const char* dir, const char* name) {
  if (!dir) return;
  std::ofstream out(std::string(dir) + "/" + name + ".rgb565", std::ios::binary);
  for (const auto color : pixels) {
    out.put(color >> 8);
    out.put(color & 255);
  }
  assert(out.good());
}

int main(int argc, char** argv) {
  for (auto vfo : {VFO_A, VFO_B}) {
    globalSettings.activeVfo = VFO_A;
    uint32_t previous = 7171000;
    drawVfoDigits(vfo, previous, 0, true);
    fills = borders = 0;
    drawVfoDigits(vfo, 7171010, previous, false);
    assert(fills == 1 && borders == 0);
    previous = 7171010;

    const auto verifyIncrement = [&](uint32_t next) {
      fills = borders = 0;
      drawVfoDigits(vfo, next, previous, false);
      assert(fills > 0 && borders == 0);
      const auto incremental = pixels;
      drawVfoDigits(vfo, next, 0, true);
      assert(pixels == incremental);
      previous = next;
    };
    for (uint32_t next : {9999999, 10000000, 9999999, 30000000,
                         500000, 999999, 1000000, 999999, 8888888, 7111111}) {
      verifyIncrement(next);
    }
    for (uint32_t next = 500000; next <= 30000000; next += 100000) {
      verifyIncrement(next);
    }
  }
  const char* dir = argc == 2 ? argv[1] : nullptr;
  globalSettings.vfoA = {7171000, VFO_MODE_USB};
  globalSettings.vfoB = {28740000, VFO_MODE_USB};
  render();
  dump(dir, "rx");
  const auto rx = pixels;
  assert(pixels[2 * 320 + 259] == COLOR_INACTIVE_VFO_BACKGROUND);
  globalSettings.txActive = true;
  drawTx();
  assert(pixels[2 * 320 + 259] == COLOR_TRANSMIT);
  dump(dir, "tx");
  globalSettings.txActive = false;
  drawTx();
  assert(pixels == rx);

  int16_t selected;
  initSelector(&selected, mainMenuButtons, MAIN_MENU_NUM_BUTTONS, MorsePlaybackType_e::PlayChar);
  assert(pixels[24 * 320 + 5] == COLOR_ACTIVE_BORDER);
  adjustSelector(&selected, MENU_KNOB_COUNTS_PER_ITEM, mainMenuButtons,
                 MAIN_MENU_NUM_BUTTONS, MorsePlaybackType_e::PlayChar);
  assert(pixels[24 * 320 + 5] == COLOR_BACKGROUND);
  assert(pixels[70 * 320 + 5] == COLOR_ACTIVE_BORDER);
  endSelector(mainMenuButtons[1]);
  assert(pixels == rx);

  globalSettings.ritOn = true;
  globalSettings.ritFrequency = 7171000;
  globalSettings.vfoA.frequency += 50;
  render();
  dump(dir, "rit");
  assert(pixels != rx);
  globalSettings.ritOn = false;
  globalSettings.vfoA.frequency -= 50;
  globalSettings.activeVfo = VFO_B;
  render();
  assert(pixels[25 * 320 + 6] == COLOR_INACTIVE_BORDER);
  assert(pixels[71 * 320 + 6] == COLOR_ACTIVE_BACKGROUND);
  dump(dir, "vfo-b");
  const auto vfo_b = pixels;
  globalSettings.splitOn = true;
  render();
  assert(pixels != vfo_b);
  assert(pixels[118 * 320 + 254] == COLOR_ACTIVE_BACKGROUND);
  dump(dir, "split-b");
  globalSettings.activeVfo = VFO_A;
  render();
  assert(pixels[25 * 320 + 6] == COLOR_ACTIVE_BACKGROUND);
  dump(dir, "split-a");
  std::cout << "Display regressions passed for digit carries, RX, TX, RIT, split, both VFOs and encoder selection\n";
}
