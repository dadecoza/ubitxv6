#pragma once

#include "colors.h"

// RGB565 palette shared by the operating screen and secondary menus.
constexpr uint16_t COLOR_BACKGROUND = 0x0862;
constexpr uint16_t COLOR_TEXT = 0xF7DF;
constexpr uint16_t COLOR_ACTIVE_VFO_BACKGROUND = 0x0925;
constexpr uint16_t COLOR_INACTIVE_VFO_BACKGROUND = 0x10C4;
constexpr uint16_t COLOR_INACTIVE_TEXT = COLOR_TEXT;
constexpr uint16_t COLOR_INACTIVE_BACKGROUND = 0x1926;
constexpr uint16_t COLOR_INACTIVE_BORDER = 0x3A6B;
constexpr uint16_t COLOR_ACTIVE_BACKGROUND = 0x4F7E;
constexpr uint16_t COLOR_ACTIVE_TEXT = COLOR_BACKGROUND;
constexpr uint16_t COLOR_ACTIVE_BORDER = COLOR_TEXT;
constexpr uint16_t COLOR_VERSION_TEXT = 0x9D98;
constexpr uint16_t COLOR_TRANSMIT = 0xC106;
