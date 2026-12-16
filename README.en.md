# PaperDIY Reader

**Languages:** [Español](README.md) · **English** · [简体中文](README.zh-CN.md) · [日本語](README.ja.md)

Feature-rich reading firmware for the **M5Stack PaperDIY** (ESP32-S3 + 4.7"
ED047TC1 E Ink panel, 960×540, 16 grays), built on
[CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader)
2.1 (`develop` branch, MIT). The goal is not a POC: it is an e-reader with a
library, settings, fonts, a dictionary, sync, OPDS/Calibre and everything else
that makes the device usable every day.

From `2.0.0-12` it also runs, experimentally, on the
**Waveshare ESP32-S3-ePaper-3.97** (see
[Waveshare ESP32-S3-ePaper-3.97](#waveshare-esp32-s3-epaper-397-experimental)).

> **Last release:** `2.1.0-9` is the last release from this fork with images
> for the Waveshare 3.97; upstream already publishes
> `crosspoint-2.1.0-ws397.bin` and the next fork release is PaperDIY-only.

> **Status:** the firmware builds, boots and is used for reading on a real
> PaperDIY. Latest release:
> [`2.1.0-9`](https://github.com/dcarnicer/paperdiy-reader/releases/latest)
> (2026-12-16), on CrossPoint `2.1.0` (`ebccd997`) and FreeInk SDK
> `f588436f`. Its
> `make smoke` (25 steps) passed on a PaperDIY.
>
> Validated on hardware: screen, buttons, battery, SD, Wi-Fi, web UI, EPUB
> reading, OPDS, Calibre wireless, KOReader Sync, OTA, USB drive, StarDict
> dictionary, auto-sleep with the cover screen and a 250+ page reading run
> without errors or leaks. Pending: pairing a real BLE remote, measuring sleep
> current and a visual check of ghosting after long reading. The validation
> history is in [`CHANGELOG.md`](CHANGELOG.md) (Spanish),
> [`docs/paperdiy/06-porting.en.md`](docs/paperdiy/06-porting.en.md) and
> [`docs/paperdiy/12-serial-testing.md`](docs/paperdiy/12-serial-testing.md)
> (Spanish).
>
> **Downstream fork:** `main` mirrors `upstream/develop`; `paperdiy` is our
> working branch. The `freeink-sdk` SDK is vendored so the repo can be cloned
> and built without submodules. See
> [`docs/paperdiy/10-fork-maintenance.md`](docs/paperdiy/10-fork-maintenance.md).

## Install

On the PaperDIY:

- **M5Burner** (easiest): choose *M5Stack PaperDIY*, find
  **CrossPoint for PaperDIY (community port)**, press *Erase* if the board
  has another firmware, then *Burn*.
- **M5Launcher**: install it from `M5Launcher > OTA`; see
  [M5Launcher](#m5launcher).
- **esptool**: download `crosspoint-paperdiy-latest.bin` from the
  [latest release](https://github.com/dcarnicer/paperdiy-reader/releases/latest),
  put the board in download mode (hold power ~10 s until the red LED blinks)
  and write it at `0x0` (this erases the previous firmware's settings, not the
  books on the SD):

  ```bash
  esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX write-flash 0x0 crosspoint-paperdiy-latest.bin
  ```

Insert a FAT32/exFAT microSD card with `.epub` books and power on. Later
versions arrive through `Check for Updates`, or by copying the release's
`crosspoint-paperdiy-<version>-ota.bin` to the SD root
(`SD Card Firmware Update`). Under M5Launcher the reader only notifies you;
update from Launcher.

The Waveshare 3.97 has its own images; see
[its section](#waveshare-esp32-s3-epaper-397-experimental).

## Why this repo

The `melastmohican/m5paperdiy-arduino-examples` example repo proves that the
panel and buttons work, but its `EpubReader` is a port of atomic14's reader:
no persistence, no library, no settings, no Wi-Fi, no deep sleep and a full
refresh on every page. CrossPoint already solves the EPUB engine, layout,
fonts, SD cache, library, dictionary, OPDS, Calibre, KOReader Sync, web UI and
OTA. What was missing was the PaperDIY board layer.

This repo adds that layer:

- `M5PAPER_DIY` profile inside `freeink-sdk` (display, buttons, battery,
  power, wake);
- `BoardPaperDiy` with the ED047TC1 parallel bus and the **M5PM1** EPD rail;
- `paperdiyLgfxConfig` reusing the PaperS3 bus (same pins except OE);
- battery/charge status through the M5PM1;
- PM1 power button as `BTN_POWER`, shutdown on battery and deep-sleep fallback
  over USB, waking with A/B;
- framebuffer in PSRAM (`FREEINK_FB_PSRAM`);
- configurable OTA (`CROSSPOINT_OTA_RELEASES_URL`) so it does not download
  official firmware;
- PlatformIO environment `paperdiy`.

## Hardware

| | PaperDIY |
|---|---|
| SoC | ESP32-S3-WROOM-1-N16R8, 240 MHz |
| Flash / PSRAM | 16 MB / 8 MB Octal |
| Display | ED047TC1 4.7" 960×540, 16 grays, 8-bit parallel bus |
| Input | 2 user buttons (GPIO4 = A, GPIO3 = B), power button managed by the PM1 |
| Power | M5PM1; 140 mAh battery; USB-C |
| SD | microSD over SPI (SCLK39 / MISO40 / MOSI38 / CS47) |
| Connectivity | 2.4 GHz Wi-Fi + BLE 5 |
| Missing | touch, frontlight, RTC, IMU, audio |

The panel bus is **the same as the M5Paper S3's, except OE**: D0–D7 =
6,14,7,12,9,11,8,10; CL=16, LE=15, SPH=13, SPV=17, CKV=18, PWR=46. The PaperDIY
also needs the M5PM1 EPD rail (GPIO2 over I²C on SDA41/SCL42), and XOE follows
that rail: there is no OE GPIO, and G45 (the S3's OE) is MCLK on the FPC-I2S
connector.

### 3D case

The M5Stack **PaperDIY Complete Kit** includes a PLA-printed case. Our current
case is **v21**, as STL files in [`hardware/3d/v21/`](hardware/3d/v21/): back
cover with a MagSafe ring recess, front frame, a rocker bar for A/B and a lever
for button C (power). The
previous version,
[`hardware/3d/PaperDIY_kit_completo.3mf`](hardware/3d/PaperDIY_kit_completo.3mf),
is a modified official model with the three original buttons and opens as a
Bambu Studio project.

The original model, the M5Stack MIT license and the M2 screw warning are in
[`hardware/README.en.md`](hardware/README.en.md).

## Controls (2 buttons)

CrossPoint uses `InputStyle::DigitalTwoButton`, designed for exactly two
buttons:

| Gesture | Action |
|---|---|
| **A** (GPIO4) short | up / previous page / move selection up |
| **B** (GPIO3) short | down / next page / move selection down |
| **A** long | back / exit |
| **B** long | confirm / select |
| **A + B** | power button (power menu / sleep) |
| Power short | configured action; defaults to sleep/power off (the PM1 delivers the click to the firmware) |
| Power double-click | hardware power off (if the PM1 keeps it enabled) |
| Power ~10 s | download mode (red LED; screen may freeze) |
| Power from off | power on |

Power behavior differs from the factory firmware: with
`PAPERDIY_PM1_APP_POWER_BUTTON=1` (default), the PM1 single-click reset is
disabled so the click reaches CrossPoint. If you prefer the factory reset,
build with `-DPAPERDIY_PM1_APP_POWER_BUTTON=0`; then use A+B to sleep.

Navigation is the main hardware limitation. The plan includes button remapping,
contextual shortcuts and **BLE page turner** (already compiled) so pages can
be turned with a remote or a phone.

## What's included (inherited from CrossPoint 2.1)

- **EPUB 2/3 engine**: CSS, images, hyphenation, kerning, tables, footnotes,
  chapter navigation, CJK ruby, RTL, focus mode, orientation.
- **Library**: title/author index, covers, recent books, search, file browser,
  SD cache.
- **Reading**: saved position, bookmarks, highlights/clippings, go to %, auto
  page turn, themes, night mode, typefaces and sizes.
- **StarDict dictionary** and word lookup.
- **Sync**: KOReader Sync, Calibre wireless, OPDS (with search and paging),
  WebDAV, web UI for uploading books, OTA.
- **Formats**: `.epub`, `.xtc/.xtch`, `.txt`, `.bmp`.
- **Fonts**: built-in + TTF/OTF on SD.
- **International**: 35 UI languages (Spanish included).
- **PaperDIY**: BLE HID host (page turner) and USB Mass Storage enabled in the
  `paperdiy` environment.

## Build

Requirements: PlatformIO Core, `python3` and an internet connection the first
time (the isolated core downloads the platform, framework and toolchain;
~5 GB).

```bash
make build
# equivalent to:
core="$(make -s core-dir)" && PLATFORMIO_CORE_DIR="$core" python3 scripts/pio_lock.py pio run -e paperdiy
```

The binary is written to:

```
.pio/build/paperdiy/firmware.bin          # app (offset 0x10000)
.pio/build/paperdiy/firmware.factory.bin  # full image (offset 0x0)
```

If your global `~/.platformio` is healthy, `pio run -e paperdiy` also works.
The `Makefile` uses an isolated core so the build is reproducible even with old
packages. `scripts/pio_core_dir.py` picks it: one core per pinned platform
release, outside the repository, for example
`~/.platformio-cores/pioarduino-55.03.311` (`make -s core-dir` prints the
path). Every clone and worktree on that release shares it, so the ~5 GB are
downloaded once per release; another release gets its own core. Environments
with `custom_sdkconfig` (`default`, `slim`, `sticky`…) still use
`.platformio-core/` inside the checkout, because pioarduino rebuilds the
framework inside the core. To use another folder: `make build CORE_DIR=/path`.
`make` (build, flash, size, clean), `scripts/build.sh` and `scripts/flash.sh`
lock the core (`scripts/pio_lock.py`): if two of them use the same core, the
second waits until the first finishes. A `pio run` started without
`pio_lock.py` does not take the lock.

If you don't build environments with `custom_sdkconfig`, a `.platformio-core/`
left by older builds is no longer used and can be deleted. After a platform bump, delete the old core in
`~/.platformio-cores` once no branch uses it; deleting a core makes every
checkout on that release download it again. `.pio/` is a local cache
(git-ignored) that `make build` recreates.

## Flash

1. Connect the PaperDIY over USB-C.
2. Hold the power button for ~10 s until the red LED blinks (download mode).
3. First install (full image, includes bootloader and partition table):

```bash
make flash-factory PORT=/dev/cu.usbmodemXXXX
```

To update the app only (keeps bootloader/partitions):

```bash
make flash PORT=/dev/cu.usbmodemXXXX
```

Or, for full control:

```bash
# app update (keeps bootloader/partitions)
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX \
  write_flash 0x10000 .pio/build/paperdiy/firmware.bin

# first install / recovery (full image)
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX \
  write_flash 0x0 .pio/build/paperdiy/firmware.factory.bin
```

Before flashing for the first time, back up the original firmware:

```bash
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX \
  read_flash 0 0x1000000 paperdiy-original.bin
```

### M5Launcher

With [M5Launcher](https://github.com/bmorcelli/Launcher) 3.0.0 or newer
(PaperDIY port), install **CrossPoint for PaperDIY (community port)** from
`M5Launcher > OTA`, or the release's full image `crosspoint-paperdiy-latest.bin`
from the SD card (`SD > Install`), the WebUI or Favorites. It is the same image
published on M5Burner; Launcher copies only the app.

> **OTA under Launcher:** the reader does not update itself under M5Launcher.
> `Check for Updates` reports a newer version in Launcher's catalog; install it
> from `M5Launcher > OTA` and **then delete the old copy**, because Launcher
> installs each version next to the previous one. Do not flash `firmware.bin`
> at `0x10000` while Launcher is installed.

The reader detects Launcher and exposes `Settings > System > Exit to M5Launcher`; the SD firmware
update is hidden because Launcher owns the OTA partitions. To wake the reader
without going through Launcher's screen, set Launcher's
`CFG > GPIO on boot starts Launcher` to A: Launcher then only appears when A is
held at power-on. See
[`docs/paperdiy/13-m5launcher.en.md`](docs/paperdiy/13-m5launcher.en.md).

## Waveshare ESP32-S3-ePaper-3.97 (experimental)

The [Waveshare ESP32-S3-ePaper-3.97](https://www.waveshare.com/esp32-s3-epaper-3.97.htm)
is the fork's second board. It runs the same firmware with its own env
(`ws397`); the support comes from upstream (CrossPoint #3386 and FreeInk SDK
#218, both merged).

| | Waveshare 3.97 |
|---|---|
| SoC | ESP32-S3-WROOM-1-N16R8, 240 MHz |
| Flash / PSRAM | 16 MB / 8 MB Octal |
| Display | 3.97" 800×480 black and white, SSD1677 controller over SPI; grays through a LUT |
| Input | side rocker (Up / OK / Down) and BOOT; the PWR key does not reach the firmware |
| Power | AXP2101 PMIC (marked TG28): battery and charging |
| SD | microSD over 4-bit SDMMC |
| Other | PCF85063 clock, QMI8658 IMU, 2.4 GHz Wi-Fi + BLE 5; ES8311 audio unused |

| Key | Action |
|---|---|
| Up / Down | move the selection; turn pages |
| OK | select |
| BOOT short | back |
| BOOT held | sleep |
| BOOT while asleep | wake (hold it for a moment) |

There is no button-hint row: the board has no front buttons.

**Install:** if you want to keep the firmware the board ships with, back it up
first (on our unit, reading the whole flash in one go with esptool failed; see
the doc linked below). Then download `crosspoint-ws397-latest.bin` from the
release and flash it with the board connected over USB-C:

```bash
esptool --chip esp32s3 --port /dev/cu.usbmodemXXXX write-flash 0x0 crosspoint-ws397-latest.bin
```

Flashing at `0x0` erases the previous firmware's settings but not the books on
the SD. Later versions arrive through `Check for Updates`, which looks for
`crosspoint-ws397-<version>-ota.bin` in the release; you can also copy that
file to the SD root and use `SD Card Firmware Update`, or run
`make flash ENV=ws397` if you build. `File Transfer → USB Drive` mounts the SD
on the computer. There is no M5Burner or M5Launcher for this board.

Details, flashing, backup and limitations in
[`docs/paperdiy/15-waveshare-397.md`](docs/paperdiy/15-waveshare-397.md) (Spanish).

## Structure

```
.
├── src/                  # CrossPoint app (activities, reader, UI, network)
├── lib/                  # Epub, GfxRenderer, EpdFont, HAL, etc.
├── freeink-sdk/          # hardware SDK + board profiles
│   └── libs/hardware/
│       ├── BoardConfig/  # M5PAPER_DIY + M5Pm1
│       └── BoardPaperDiy/# ED047TC1 bus, PM1 rail, power-off
├── docs/paperdiy/        # research, hardware, roadmap, port, Waveshare 3.97
├── docs/upstream/        # original CrossPoint README/user guide
├── hardware/3d/          # 3D case (v21 and complete-kit remix)
├── platformio.ini        # `paperdiy` and `ws397` environments (+ `-test`)
└── Makefile
```

## Documentation

The detailed documentation is in Spanish. The
[documentation index](docs/paperdiy/README.en.md),
[user guide](docs/paperdiy/07-user-guide.en.md), and the
[hardware](docs/paperdiy/01-hardware.en.md) and
[port notes](docs/paperdiy/06-porting.en.md) are also available in English.

- [Research and current state](docs/paperdiy/00-research.md)
- [Hardware and pins](docs/paperdiy/01-hardware.md)
- [POC and ecosystem analysis](docs/paperdiy/02-current-state.md)
- [Feature matrix](docs/paperdiy/03-feature-matrix.md)
- [Architecture](docs/paperdiy/04-architecture.md)
- [Roadmap](docs/paperdiy/05-roadmap.md)
- [Port notes and validation](docs/paperdiy/06-porting.md)
- [PaperDIY user guide](docs/paperdiy/07-user-guide.md)
- [Sources](docs/paperdiy/08-sources.md)
- [Prior art: issue #4005 and PaperDIY PRs](docs/paperdiy/09-prior-art.md)
- [Maintaining the fork and updating upstream](docs/paperdiy/10-fork-maintenance.md)
- [Draft comment for issue #4005](docs/paperdiy/11-upstream-note.md)
- [USB testing (Spanish)](docs/paperdiy/12-serial-testing.md)
- [M5Launcher](docs/paperdiy/13-m5launcher.en.md)
- [Deterministic hardware regression (Spanish)](docs/paperdiy/14-device-regression.md)
- [Waveshare ESP32-S3-ePaper-3.97, experimental (Spanish)](docs/paperdiy/15-waveshare-397.md)
- [Size and performance review, 2.1.0-7 (Spanish)](docs/paperdiy/16-revision-tamano-rendimiento.md)

## Known limitations

- Still to measure: LUTs/ghosting after many pages and sleep current. Battery
  life was measured only with the extended 604050 cell (45.4 h / 5,448 pages
  in a drain test); the original 140 mAh kit cell was not measured in that
  test. Both curves still need validation in normal reading.
- No touch, frontlight, RTC, IMU or audio. The UI must work with 2 buttons.
- 140 mAh battery: when sleeping, the firmware asks the PM1 to power off. If
  the PM1 cuts power (the usual case, including over USB), only the power
  button turns it back on. Verified on 2026-11-05: A+B over USB powered off
  via the PM1 and A did not wake it. If USB keeps the board alive, the
  fallback is deep sleep with A/B wake.
- The physical power button is managed by the M5PM1; the firmware receives it
  as an I²C event, not as a GPIO.
- The `paperdiy` env's OTA checks this repo's releases
  (`CROSSPOINT_OTA_RELEASES_URL`) and downloads
  `crosspoint-paperdiy-<version>-ota.bin` (`CROSSPOINT_OTA_ASSET_FORMAT`); both
  are set in `platformio.ini`.
- The base is CrossPoint's `develop` branch (`2.1.0`), not an upstream stable
  release (the latest is `2.0.0`).

## Credits and license

The source code is MIT. The engine and most of the code are from
[CrossPoint Reader](https://github.com/crosspoint-reader/crosspoint-reader)
(Copyright 2025 CrossPoint Reader organization); the hardware SDK is
[FreeInk](https://github.com/Free-Ink/freeink-sdk) (MIT); the panel is driven by
M5GFX/LovyanGFX. Third-party libraries keep their own licenses.

The **compiled firmware** (the release and M5Burner `.bin` files) is
**GPLv3** because it includes wolfSSL. Every release attaches a `LICENSE` with
the full license texts, third-party notices and source revisions; see
[`licenses/README.md`](licenses/README.md).

The 3D case is a remix of [M5Stack](https://github.com/m5stack/M5_Hardware)'s
MIT model and is MIT as well. See [LICENSE](LICENSE) and [NOTICE](NOTICE).

> This is a translation of the Spanish README. If they differ, the Spanish
> version is authoritative. Detailed documentation is currently Spanish-only.
