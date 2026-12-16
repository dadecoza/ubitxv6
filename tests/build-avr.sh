#!/usr/bin/env bash
set -euo pipefail
sketch=$(cd "$(dirname "$0")/.." && pwd)
if [[ $(basename "$sketch") != ubitxv6 ]]; then
  echo "Arduino requires the sketch directory to be named ubitxv6." >&2
  exit 1
fi
exec "${ARDUINO_CLI:-arduino-cli}" compile \
  --fqbn arduino:avr:nano:cpu=atmega328old \
  --build-property compiler.c.extra_flags=-mcall-prologues \
  --build-property "compiler.cpp.extra_flags=-mcall-prologues ${CAT_TX_FLAGS:-}" \
  --build-property 'compiler.c.elf.extra_flags=-mrelax -mcall-prologues' \
  "$@" "$sketch"
