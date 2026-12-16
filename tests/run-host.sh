#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
test_dir=$(mktemp -d)
trap 'rm -r "$test_dir"' EXIT
"${CXX:-c++}" -std=c++17 -g -fsanitize=undefined -fno-sanitize-recover=all \
  -I tests/host -I . tests/host/firmware.cpp \
  ubitx_cat.cpp settings.cpp tuner.cpp bands.cpp touch.cpp ui_touch.cpp -o "$test_dir/firmware"
"$test_dir/firmware"

"${CXX:-c++}" -std=c++17 -g -fsanitize=undefined -fno-sanitize-recover=all \
  -ffunction-sections -fdata-sections -Wl,--gc-sections \
  -I tests/host -I . tests/host/display.cpp menu_main_buttons.cpp utils.cpp button.cpp menu_utils.cpp settings.cpp bands.cpp callsign.cpp version.cpp -o "$test_dir/display"
"$test_dir/display" ${DISPLAY_DUMP_DIR:+"$DISPLAY_DUMP_DIR"}
