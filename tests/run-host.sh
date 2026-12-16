#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
test_dir=$(mktemp -d)
trap 'rm -r "$test_dir"' EXIT
"${CXX:-c++}" -std=c++17 -g -fsanitize=undefined -fno-sanitize-recover=all \
  -I tests/host -I . tests/host/firmware.cpp \
  ubitx_cat.cpp settings.cpp tuner.cpp bands.cpp touch.cpp ui_touch.cpp -o "$test_dir/firmware"
"$test_dir/firmware"
