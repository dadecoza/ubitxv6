#include <array>
#include <cassert>
#include <cstdint>
#include <initializer_list>
#include <iostream>

#include <avr/pgmspace.h>
#include "PDQ_MinLib/gfxfont.h"
#include "PDQ_MinLib/FreeSansBold9pt7b.h"
#include "menu_main_buttons.h"

SettingsRam globalSettings;
static std::array<uint16_t, 320 * 48> pixels;
static unsigned fills, borders;

static void pixel(unsigned x, unsigned y, uint16_t color) {
  assert(x < 320 && y < 48);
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

void displayChar(int16_t x, int16_t y, unsigned char c, uint16_t color, uint16_t) {
  assert(c >= 0x20 && c <= 0x83);
  const auto& glyph = FreeSansBold9pt7bGlyphs[c - 0x20];
  assert(glyph.bitmapOffset < 0x8000);
  for (unsigned row = 0; row < glyph.height; ++row) {
    for (unsigned col = 0; col < glyph.width; ++col) {
      const unsigned bit = row * glyph.width + col;
      const uint8_t data = FreeSansBold9pt7bBitmaps[glyph.bitmapOffset + bit / 8];
      if (data & (0x80 >> (bit % 8))) {
        pixel(x + glyph.xOffset + col, y + glyph.yOffset + row, color);
      }
    }
  }
}

int main() {
  for (auto vfo : {VFO_A, VFO_B}) {
    globalSettings.activeVfo = VFO_A;
    uint32_t previous = 7171000;
    drawVfoDigits(vfo, previous, 0, true, true);
    fills = borders = 0;
    drawVfoDigits(vfo, 7171010, previous, false, false);
    assert(fills == 1 && borders == 0);
    previous = 7171010;

    for (uint32_t next : {9999999, 10000000, 30000000, 500000, 999999, 1000000, 8888888, 7111111}) {
      fills = borders = 0;
      drawVfoDigits(vfo, next, previous, false, false);
      assert(fills > 0 && borders == 0);
      const auto incremental = pixels;
      drawVfoDigits(vfo, next, 0, true, true);
      assert(pixels == incremental);
      previous = next;
    }
  }
  std::cout << "VFO incremental pixels match full draws across digit and frequency widths\n";
}
