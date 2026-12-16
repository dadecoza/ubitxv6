#include "ui_touch.h"

#include <Arduino.h>

#include "button_timing.h"
#include "touch.h"

ButtonPress_e checkTouch(Point *const touch_point_out){
  static uint32_t pressed_at;
  static uint32_t last_contact_at;
  static Point contact;
  static bool pressed;
  static bool long_reported;
  const uint32_t now = millis();
  Point sample;
  if (readTouch(&sample) && scaleTouch(&sample)) {
    contact = sample;
    last_contact_at = now;
    if (!pressed) {
      pressed = true;
      long_reported = false;
      pressed_at = now;
    }
    if (!long_reported && now - pressed_at >= LONG_PRESS_TIME_MS) {
      long_reported = true;
      *touch_point_out = contact;
      return ButtonPress_e::LongPress;
    }
  } else if (pressed && now - last_contact_at >= DEBOUNCE_DELAY_MS) {
    pressed = false;
    if (!long_reported && last_contact_at - pressed_at >= DEBOUNCE_DELAY_MS) {
      *touch_point_out = contact;
      return ButtonPress_e::ShortPress;
    }
  }
  return ButtonPress_e::NotPressed;
}
