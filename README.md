# uBITX V6 firmware

This fork of Reed R1.5.1 improves CAT and transmit reliability, speeds up tuning
updates, and gives the stock uBITX V6 a dark, high-contrast touchscreen interface.
It runs on the original Arduino Nano and ILI9341 display without hardware
modifications.

![Modernized uBITX V6 in receive mode, with both VFOs and all main controls](docs/images/rx-960x720.png)

[Native 320 × 240 receive preview](docs/images/rx-320x240.png). The previews
use the implemented firmware layout, RGB565 colours, and existing font and icons.
The enlarged files use 3× nearest-neighbour scaling.

Based on [Reed N's uBITX V6 firmware](https://github.com/reedbn/ubitxv6/), itself
forked from [Ashhar Farhan's original uBITX V6 firmware](https://github.com/afarhan/ubitxv6/).
Reed's Morse readback for sightless operation, Quick List memories, reference
values in settings, and cancellable touch recalibration are retained.
See the [Reed user manual](https://docs.google.com/document/d/1jlllZbvFMCzO1MJLzlJDGb10HXSehlFNMDPsxGJZtvY/edit?usp=drivesdk)
for operating controls.

## Hardware

- HF Signals uBITX V6 with its stock Raduino, 16 MHz ATmega328P Arduino Nano,
  Si5351A synthesizer, and 320 × 240 ILI9341 touchscreen.
- The verified target uses the Nano **ATmega328P (Old Bootloader)**
  configuration at **57,600 baud** for programming. The application limit
  is **30,720 bytes** and total SRAM is **2,048 bytes**.
- Receive tuning covers **500 kHz–30 MHz**. The separate transmit limits are
  listed below. A USB cable provides the connection for programming and CAT.

[HF Signals hardware documentation](https://www.hfsignals.com/index.php/ubitx-v6/) ·
[Arduino Nano processor and bootloader selection](https://support.arduino.cc/hc/en-us/articles/4401874304274-Select-the-right-processor-for-Arduino-Nano)

## Changes from Reed R1.5.1

- **CAT and Hamlib.** The five-byte FT-817 parser expires interrupted commands,
  handles timer rollover, and validates BCD frequency fields and supported
  modes. CAT VFO switching retunes immediately. Receive status returns
  `0xFF` for the `F7` query, and repeated PTT requests retain the `0xF0`
  acknowledgement. Live checks used Hamlib 4.6.2 and the Hamlib 4.7.1 backend
  bundled with WSJT-X 3.0.2. Select **Yaesu FT-817**, **38,400 baud, 8N2** for CAT.
- **Transmit control.** The firmware checks the actual RIT or split transmit
  frequency and blocks CAT frequency, mode, VFO, and split changes during TX.
  CAT and physical PTT have separate ownership. CAT PTT times out after
  180 seconds of continuous transmission by default and requires an OFF
  command before rearming. Physical PTT is debounced.
- **EEPROM and touch.** Calibration is range-checked with the original EEPROM
  layout. Settings reset retains valid calibration, and CAT display refreshes
  do not save temporary VFO settings. Touch coordinates are validated, and
  press and release debounce let the foreground loop service CAT.
- **Display.** The dark cyan layout has large fixed-position frequency digits,
  a clear active VFO, a red TX badge, and a visible encoder selection outline.
  All seven original band buttons remain. Ordinary tuning repaints individual
  changed digit cells, and synthesizer programming happens in the radio-control
  path. Secondary menus share the palette and retain their controls.

| Transmit | RIT enabled |
| --- | --- |
| ![Transmit state with red TX indicator](docs/images/tx-960x720.png) | ![RIT enabled with separate transmit base frequency](docs/images/rit-960x720.png) |
| [Native TX preview](docs/images/tx-320x240.png) | [Native RIT preview](docs/images/rit-320x240.png) |

## Measured performance

Timings are medians from the stock Nano and display. The baseline is the
reliability build at `75ff0f1`, before either display phase. LCD measurements
used temporary instrumentation. The encoder benchmark injected a 50 Hz tuning
step into the normal encoder tuning path.

| Measurement | Baseline | Final |
| --- | ---: | ---: |
| Full main-screen redraw | 448.95 ms | 476.66 ms |
| VFO repaint after CAT tuning | 73.14 ms | 5.80 ms |
| Encoder tune and repaint | 74.07 ms | 13.16 ms |
| CAT set and readback, mostly one changed digit | 85.10 ms | 17.36 ms |
| CAT set and readback, alternating larger jumps | 87.16 ms | 25.27 ms |

A full redraw costs about 28 ms more with the larger glyphs. During ordinary
tuning, VFO repaint p95 is **10.40 ms**, and CAT frequency changes program the
synthesizer once instead of twice.

The verified build uses **30,512 of 30,720 bytes of flash** and **849 of 2,048
bytes of static SRAM**. That leaves **208 bytes of application flash** and
**1,199 bytes of SRAM** for stack and runtime use.

## Build and test

Install **Arduino CLI 1.2.2** and the **Arduino AVR Boards 1.8.8** core. On a
Linux development host, install a C++17 compiler with UBSan for the host tests.
The build script sets the compiler and linker flags needed to fit the binary.

```sh
git clone https://github.com/dadecoza/ubitxv6.git
cd ubitxv6
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
tests/run-host.sh
tests/build-avr.sh --output-dir "$PWD/build"
```

Keep the sketch directory named `ubitxv6`. The application upload file is
`build/ubitxv6.ino.hex`. To customize the continuous CAT PTT timeout, set
`CAT_TX_FLAGS=-DCAT_TX_TIMEOUT_MS=<milliseconds>` when running the build script.

## Back up and install

Close CAT clients and release TUNE and PTT. Confirm the radio's serial device
and bootloader before programming. Keep the original full flash and complete
EEPROM backups locally. EEPROM contains your oscillator, BFO and touchscreen
calibration. Avoid a factory reset during installation.

The following Linux example uses AVRDUDE and the verified old bootloader.
Replace `PORT` with your confirmed device. Read both memories twice and compare
the captures before proceeding.

```bash
set -e
PORT=/dev/ttyUSB0
mkdir -p backups
for capture in a b; do
  avrdude -c arduino -p m328p -P "$PORT" -b 57600 -n -A \
    -U "flash:r:backups/flash-$capture.bin:r" \
    -U "eeprom:r:backups/eeprom-$capture.bin:r"
done
cmp backups/flash-a.bin backups/flash-b.bin
cmp backups/eeprom-a.bin backups/eeprom-b.bin
test "$(wc -c < backups/flash-a.bin)" -eq 32768
test "$(wc -c < backups/eeprom-a.bin)" -eq 1024
head -c 30720 backups/flash-a.bin > backups/original-application.bin
(cd backups && sha256sum *.bin > SHA256SUMS)
```

Upload the application HEX and verify it. Then read EEPROM again and compare
all 1,024 bytes with the backup.

```bash
avrdude -c arduino -p m328p -P "$PORT" -b 57600 -D \
  -U flash:w:build/ubitxv6.ino.hex:i
avrdude -c arduino -p m328p -P "$PORT" -b 57600 -n -A \
  -U eeprom:r:backups/eeprom-after.bin:r
cmp backups/eeprom-a.bin backups/eeprom-after.bin
```

For rollback with the verified old bootloader, use the same flash-only upload
command with `-U flash:w:backups/original-application.bin:r`. Preserve the
bootloader and EEPROM. See [Ashhar Farhan's original uBITX V6 upload walkthrough](https://www.youtube.com/watch?v=3n_V3prSJ_E).

## Personalize the callsign

Edit `CALLSIGN_STRING_PRIVATE` in [`callsign.cpp`](callsign.cpp), rebuild, and
upload the application. This fork displays `ZR1RF` by default. Check the build
size and screen fit after changing the text.

## Transmit band configuration

The limits below are the **configured dial-frequency guard** in
[`bands.cpp`](bands.cpp), with South African 80 m and 40 m edges.

| Band | Configured MHz |
| --- | --- |
| 80 m | 3.500–3.800 |
| 40 m | 7.000–7.200 |
| 30 m | 10.100–10.150 |
| 20 m | 14.000–14.350 |
| 17 m | 18.068–18.168 |
| 15 m | 21.000–21.450 |
| 10 m | 28.000–29.700 |

Check the rules and band plan for your location and licence class before
transmitting. Outside South Africa, adapt the matching limits in `bands.cpp`
and rebuild as needed. The guard checks the dial frequency. The operator
must account for occupied bandwidth, permitted modes, licence class and power.
[ICASA amateur-band regulations](https://www.icasa.org.za/uploads/files/Radio-Frequency-Spectrum-Regulations-2015.pdf#page=91) ·
[ICASA National Radio Frequency Plan](https://app3.icasa.org.za/)

## Known limitations

- CAT emulates the FT-817 commands needed for the supported uBITX controls.
  The FT-817 byte stream has no frame delimiter or checksum, so recovery from
  a lost byte in a continuous stream may require an idle gap.
- A full main-screen redraw is still visible when returning from a menu.
  Legacy blocking operations, including some Morse and keyer paths, can
  delay foreground processing.
- TX is limited to the seven configured bands. Receive stays available
  across the supported range. The CAT transmit timeout applies to CAT PTT.
- Live validation covered CAT tuning, VFO and split switching, RIT
  restoration and PTT release on a physical uBITX V6. RF power, spectral
  purity and occupied bandwidth were outside the firmware measurements.

## License

Most of the firmware is released under the **GNU GPL v3**, following Ashhar
Farhan's original project. The files in `PDQ_MinLib` come from
[XarkLabs' PDQ_GFX_Libs](https://github.com/XarkLabs/PDQ_GFX_Libs) and carry
Adafruit's BSD licence. The files in `toneAC2` come from
[Arduino toneAC2](https://bitbucket.org/teckel12/arduino-toneac2/wiki/Home)
and are GPL v3 licensed. The existing source notices apply.
