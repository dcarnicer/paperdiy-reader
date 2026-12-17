# Changelog de M5Burner

Última publicación en el catálogo: **2.1.0-8** (enviada el 13/12/2026 desde
la web con la portada `m5burner/cover.png`; comprobada su publicación en el
panel el 17/12/2026). **2.1.0-10** se envió el 17/12/2026 desde la web con la
portada `m5burner/cover.png`; el panel la marca *Pending* hasta que M5Stack la
revise. La 2.1.0-9 no se subió. **2.1.0-7** se publicó el 11/12/2026 y se
comprobó en LauncherHub el 13/12/2026. **2.1.0-6** se publicó el 07/12/2026.
**2.1.0-5**
se envió el 04/12/2026 con la portada `m5burner/cover.png`; **2.1.0-3** se
envió el 30/11/2026 desde la web (`burner.m5stack.com/developer`, visibilidad
pública). 2.1.0-2 no se subió; sus cambios van incluidos en la descripción de
2.1.0-3. 2.0.0-12 no se subió; sus cambios van incluidos en la descripción de
2.1.0-1. La subida es manual: confirma el catálogo y actualiza esta línea solo
después de publicar.

## Short description for M5Burner (EN)

## CrossPoint for PaperDIY 2.1.0-10

Based on CrossPoint 2.1.0 (`665c2ec2`) and FreeInk SDK `f588436f`. Update from
2.1.0-9.

### Improvements and fixes

- Progress shows 100% only at the end of the book; cached chapters are
  paginated once on first open (`section.bin` v81).
- Wi-Fi: a refused scan is retried before showing an empty network list and the
  first automatic connection gets the full 15 s timeout.
- The reader stays awake while automatic page turn is running.
- Arabic AE (U+06D5) renders connected.
- The Waveshare 3.97 is no longer built by this fork: 2.1.0-9 was its last
  release; use upstream CrossPoint 2.1.0 or later for ws397 images.

### License

GPLv3: the combined firmware includes wolfSSL. The source code is MIT. Source
code, license texts and third-party notices (`LICENSE`):
https://github.com/dcarnicer/paperdiy-reader/releases/tag/v2.1.0-10

## CrossPoint for PaperDIY 2.1.0-9

Based on CrossPoint 2.1.0 (`ebccd997`) and FreeInk SDK `f588436f`. Update from
2.1.0-8.

### Improvements and fixes

- Windowed e-ink refresh for partial updates: catalog, download/update
  progress and OTA notices refresh only the changed region on supported panels.
- The dictionary vocabulary file moves from `/Vocabulary.txt` to
  `/vocabulary.jsonl`; the old file is not migrated and remains on the SD.
- EPUBs are not loaded when their reading progress already comes from cache.
- Updated translations for the OPDS feed limit, Hold Select for keypad, and
  server file name; sleep setting names clarified.
- No PaperDIY-specific hardware change: the EEGO A4 VCOM calibration and
  UC8179 panel work in the SDK does not apply to the PaperDIY.

### License

GPLv3: the combined firmware includes wolfSSL. The source code is MIT. Source
code, license texts and third-party notices (`LICENSE`):
https://github.com/dcarnicer/paperdiy-reader/releases/tag/v2.1.0-9

## CrossPoint for PaperDIY 2.1.0-8

Based on CrossPoint 2.1.0 (`e204e686`) and FreeInk SDK `ebbd3f59`. Update from
2.1.0-7.

### Improvements and fixes

- Each book's cache now follows the file's size and date, so a different book
  copied under the same name no longer reuses the old cache. The existing
  cache is moved the first time a book is opened or its cover is shown on
  Home: reading progress is kept, chapters are paginated again once, and that
  first use (also the first Home after updating) can take a few seconds
  longer.
- OPDS: a notice at the bottom when a feed has more entries than can be shown.
- Reading sessions sent to CrossPoint Sync include the reader's time, so the
  server can correct a clock that runs ahead.

### PaperDIY

- No board-specific change in this release: the panel, PM1 and SD paths are
  unchanged.
- Full hardware smoke test passed (25 steps).

### License

GPLv3: the combined firmware includes wolfSSL. The source code is MIT. Source
code, license texts and third-party notices (`LICENSE`):
https://github.com/dcarnicer/paperdiy-reader/releases/tag/v2.1.0-8

## CrossPoint for PaperDIY 2.1.0-7

Based on CrossPoint 2.1.0 (`7286c815`) and FreeInk SDK `19a5bcce`. Update from
2.1.0-6.

### Improvements and fixes

- Faster image rendering on the ESP32-S3; BMP images are read in windows and
  gray passes skip lines outside the band being drawn.
- Text: scaled glyphs are antialiased, small caps work on the first line, CSS
  `text-transform` is supported and a dash no longer breaks before the
  punctuation that follows it. Each chapter is paginated again once, the first
  time it is opened.
- The dictionary finds capitalized Greek, Cyrillic and accented words.
- OPDS downloads can keep the file name used on the server.
- KOReader sync resumes from indexed positions.
- Home draws the cover grid once per visit and PNG covers decode faster.
- “Remap front buttons” is hidden on the PaperDIY, where it could not be
  completed with two front buttons; a saved front mapping returns to the
  default.
- M5GFX 0.3.1.

## CrossPoint for PaperDIY 2.1.0-6

Based on CrossPoint 2.1.0 (`c584cb67`) and FreeInk SDK `fe8d01fd`. Update from
2.1.0-5.

### Improvements and fixes

- Page turns pressed while the screen refreshes are remembered (up to four per
  direction) and applied together, so quick presses are not lost.
- Go to % opens a numeric keypad on a long Select press; on two-button boards
  all twelve keys are reachable.
- The plugin picker shows the installed version of each plugin.
- Kerning is no longer applied twice with kern and GPOS tables; UI fonts use
  auto hinting and variable weights; the font manifest is parsed in streaming.
- Sleep-time plugin event delivery is bounded by a time budget.
- Removed the inert “Quick return from links” setting; the frontlight settings
  are grouped in their own web card.

### Notes

- Serial input hooks (`CMD:KEY`, `CMD:TAP`, `CMD:LIGHT`) are now development
  only; production keeps `CMD:SCREENSHOT` and `CMD:BATLOG`.

## CrossPoint for PaperDIY 2.1.0-5

Based on CrossPoint 2.1.0 (`1fc308cb`) and FreeInk SDK `de19f154`. Update from
2.1.0-4.

### Improvements and fixes

- Production serial hooks to inject clicks and taps and set the frontlight
  (`CMD:KEY`, `CMD:TAP`, `CMD:LIGHT`), plus a build switch to keep the board
  awake on a test bench.
- SD font catalog: Japanese (Mincho, Gothic, Kyokasho) and Chinese fonts, with
  their licenses.
- The EPUB optimizer keeps embedded fonts that are still usable.
- Web UI: the footer no longer leaves a gap on short pages.

### PaperDIY

- No board-specific change in this release: the panel, PM1 and SD paths are
  unchanged.
- Full hardware smoke test passed (25 steps).

### Known limitations

- The Waveshare 3.97 has not been smoke-tested on this release; its last full
  run is 2.1.0-3.
- The full OTA install is still to be confirmed on the device with this
  release.
- Embedded fonts and the PSRAM render path from 2.1.0-1: ghosting and the cost
  of EPUBs with many embedded fonts are not reviewed on the device yet.
- Sync On Sleep has not been tried against a real server yet.
- Still pending: real BLE remote pairing, full Calibre transfer, idle current,
  autonomy and the visual ghosting review.

### License

GPLv3: the combined firmware includes wolfSSL. The source code is MIT. Source
code, license texts and third-party notices (`LICENSE`):
https://github.com/dcarnicer/paperdiy-reader/releases/tag/v2.1.0-5

## CrossPoint for PaperDIY 2.1.0-4

Based on CrossPoint 2.1.0 (`f7e5e655`) and FreeInk SDK `de19f154`. Update from
2.1.0-3.

### Improvements and fixes

- Table of contents: soft hyphens (the invisible hyphens some tools insert)
  no longer show as dashes in chapter titles. Books are indexed again once.
- Sleep screen: less blank-screen time before the sleeping image; the
  generation popup stays visible while a cover is prepared. The number of
  refreshes is unchanged.
- TTF reading: idle pages are prewarmed in the reading direction.
- SD fonts: a per-family fallback font and more common CJK characters and
  symbols in the interval presets.

### PaperDIY

- No board-specific change in this release: the panel, PM1 and SD paths are
  unchanged.
- Full hardware smoke test passed (25 steps).

### Known limitations

- The Waveshare 3.97 has not been smoke-tested on this release; its last full
  run is 2.1.0-3.
- The full OTA install is still to be confirmed on the device with this
  release.
- Embedded fonts and the PSRAM render path from 2.1.0-1: ghosting and the cost
  of EPUBs with many embedded fonts are not reviewed on the device yet.
- Sync On Sleep has not been tried against a real server yet.
- Still pending: real BLE remote pairing, full Calibre transfer, idle current,
  autonomy and the visual ghosting review.

### License

GPLv3: the combined firmware includes wolfSSL. The source code is MIT. Source
code, license texts and third-party notices (`LICENSE`):
https://github.com/dcarnicer/paperdiy-reader/releases/tag/v2.1.0-4

## CrossPoint for PaperDIY 2.1.0-3

Based on CrossPoint 2.1.0 (`20128df0`) and FreeInk SDK `de19f154`. Update from
2.1.0-1; it includes the changes of 2.1.0-2.

### Improvements and fixes

- Smaller firmware: the built-in fonts share their tables and use compact
  glyph records, about 266 KB less flash. All fonts and glyphs are kept.
- TXT and Markdown files that are not valid UTF-8 (old Windows-1252 or
  Latin-1 text) now open; the bad bytes show as a replacement character.
  Books opened before are converted again once.
- Reader toolbar menu: it is painted only once when it opens during a page
  turn.
- Home: an EPUB without a cover is no longer retried on every visit, and the
  cover grid only shows "Loading" while it converts an image.
- Library: the index rebuild keeps each folder open while it scans its
  subfolders.
- Dictionary: plain-text definitions use the reader's line spacing instead of
  a fixed double spacing.

### PaperDIY

- The panel no longer drives G45. On the PaperDIY that pin is MCLK on the
  FPC-I2S expansion connector, not the panel's output enable.
- Full hardware smoke test passed (25 steps).

### Known limitations

- The full OTA install is still to be confirmed on the device with this
  release.
- Embedded fonts and the PSRAM render path from 2.1.0-1: ghosting and the cost
  of EPUBs with many embedded fonts are not reviewed on the device yet.
- Sync On Sleep has not been tried against a real server yet.
- Still pending: real BLE remote pairing, full Calibre transfer, idle current,
  autonomy and the visual ghosting review.

### License

GPLv3: the combined firmware includes wolfSSL. The source code is MIT. Source
code, license texts and third-party notices (`LICENSE`):
https://github.com/dcarnicer/paperdiy-reader/releases/tag/v2.1.0-3

## Full changelog (EN)

### 2.1.0-5 — 2026-12-04

Synced with CrossPoint `1fc308cb` (5 commits since `f7e5e655`, still version
2.1.0) and FreeInk SDK `de19f154` (unchanged).

- Upstream: production serial hooks `CMD:KEY`, `CMD:TAP` and `CMD:LIGHT`, and
  `CROSSPOINT_NO_AUTO_SLEEP=1` for bench tests (#4678); Japanese (Mincho,
  Gothic, Kyokasho) and Chinese fonts in the SD catalog with licenses (#4662,
  #4674); the EPUB optimizer keeps usable embedded fonts (#4666); web UI
  footer spacing fix (#4668).
- PaperDIY port reapplied; `CMD:KEY NEXT/PREV` in the reader follows the
  reading direction.
- Builds: PaperDIY 5,398,000 B (82.3% flash, 34.4% RAM), Waveshare 3.97
  5,377,568 B (82.0% flash, 34.5% RAM); both test builds compile.
- Smoke test PASS (25 steps) on the PaperDIY (`20261204-124639`). The
  Waveshare 3.97 was not rerun on this release; last run `20261130-125000`
  (2.1.0-3).

### 2.1.0-4 — 2026-12-01

Synced with CrossPoint `f7e5e655` (5 commits since `20128df0`, still version
2.1.0) and FreeInk SDK `de19f154` (unchanged).

- Upstream: TOC titles drop soft hyphens and are stored in NFC; `book.bin`
  goes to v11 and each book is indexed once when opened (#4659). Sleep image:
  less blank-screen time, the generation popup stays visible and the white
  clean runs per paint path with the same refresh count (#4620). The TTF
  reader prewarms idle pages in the reading direction (#4661). SD fonts gain
  a per-family fallback and the CJK/symbol interval presets grow (#4664,
  #4663); the `.cpfont` format is unchanged.
- PaperDIY port reapplied without conflicts; patches change only by the
  version line.
- Builds: PaperDIY 5,394,544 B (82.2% flash, 34.4% RAM), Waveshare 3.97
  5,374,224 B (81.9% flash, 34.5% RAM); both test builds compile.
- Smoke test PASS (25 steps) on the PaperDIY (`20261201-123825`). The
  Waveshare 3.97 was not rerun on this release; last run `20261130-125000`
  (2.1.0-3).

### 2.1.0-3 — 2026-11-30

Synced with CrossPoint `20128df0` (4 commits since `dd86a5ec`, still version
2.1.0) and FreeInk SDK `de19f154` (unchanged).

- Upstream: built-in fonts share their tables and use 8-byte glyph records
  (#4609, about 266 KB less flash); TXT and Markdown with invalid UTF-8 open
  with replacement characters and their caches rebuild once (#4643); the
  reader toolbar is painted once when it opens during a page render (#4584);
  EPUBs without a cover are not retried on every Home visit (#4600).
- PaperDIY: the panel bus no longer drives G45 as output enable; the panel's
  XOE follows the M5PM1 EPD rail, and G45 is MCLK on the FPC-I2S connector
  (M5GFX `a5fdf82`).
- PaperDIY port reapplied without conflicts.
- Smoke test PASS (25 steps) on the PaperDIY (`20261130-121754`) and the
  Waveshare 3.97 (`20261130-125000`).

### 2.1.0-2 — 2026-11-27

Synced with CrossPoint `dd86a5ec` (2 commits since `a2b0d48b`, still version
2.1.0) and FreeInk SDK `de19f154` (unchanged).

- Upstream: the library index rebuild keeps each folder open while it scans
  its subfolders (#4603), and plain-text dictionary definitions use the
  reader's line spacing (#4633).
- PaperDIY port reapplied without conflicts.
- Smoke test PASS (25 steps) on the PaperDIY (`20261127-200312`) and the
  Waveshare 3.97 (`20261127-201807`).

### 2.1.0-1 — 2026-11-26

Synced with CrossPoint `a2b0d48b` (version 2.1.0; numbering restarts at
2.1.0-1) and FreeInk SDK `de19f154`.

- Upstream: embedded EPUB fonts (`@font-face`, Publisher Fonts setting),
  faster PSRAM page rendering, reuse of the open EPUB, wrapped library titles,
  4-bit BMP fix, header icon alignment, smaller flash (Adobe glyph list and
  unused FreeType features removed), TLS record and download-range fix
  (#4576), classified SD startup errors, protected SD saves and USB
  transfers, independent status-bar refresh on antialiased pages, OnePage
  board target and translations in twelve languages.
- PaperDIY port reapplied. The fork now uses upstream's Spanish, Catalan and
  Valencian strings where upstream translates them and keeps only the
  battery-profile strings.
- Section and embedded-font caches move to a new version: each book rebuilds
  its cache once.
- Smoke test PASS (25 steps) on the PaperDIY (`20261126-203815`) and the
  Waveshare 3.97 (`20261126-193226`).

### 2.0.0-12 — 2026-11-24

Synced with CrossPoint `92e8714a`, FreeInk SDK `995d9bd5` plus its `main` up
to `a7eb4cc`, and M5GFX 0.3.0. First release that also targets the Waveshare
ESP32-S3-ePaper-3.97 (separate images, not on M5Burner).

- PaperDIY: A/B move the selection again in multi-page OPDS catalogs and A on
  the first entry opens search; the on-screen keyboard walks every key with
  A/B; the OPDS login is only sent to the configured server.
- Upstream: custom UI font, vector font styles by file name, TTF prefix
  cache, long dictionary folder names, readable shaded boxes, compact Home
  header, plugin download errors and earlier frontlight off on sleep.
- Release assets now include `LICENSE`; `NOTICE` tracks the synced pins.

### 2.0.0-11 — 2026-11-22

Synced with CrossPoint `177d0694` and FreeInk SDK `995d9bd5`.

- Upstream: Sync On Sleep (optional, off by default), reading-session and
  bookmark sync with CrossPoint Sync servers, Indic script support without
  HarfBuzz, clock and battery placement normalized across built-in themes,
  reading progress on Lyra, WebUI plugin navigation, selected file name in the
  file-browser popup, web rename keeps the extension, sleep image cleared when
  replaced, and clipping and BMP fixes.
- SDK: new Seeed reTerminal E1001 board, size-checked SD file reads, and dark
  mode and UC8279C A4 refresh improvements. No PaperDIY behaviour change
  expected.
- PaperDIY port reapplied. The new sleep-WiFi battery check uses the PaperDIY
  battery presentation, and the reader menu still scrubs the page underneath
  with a cleanup refresh.
- Spanish, Catalan and Valencian translations for Sync On Sleep.
- Patches regenerated against the new pins and verified with `git apply
  --check`. Build 5,528,960 B (84.3% flash, 34.1% RAM). Full `make smoke`
  passed on this tree (25 steps, run `20261122-193337`).

### 2.0.0-10 — 2026-11-19

Synced with CrossPoint `209cb53a` and FreeInk SDK `634a3f8c`.

- Upstream: full-tone image rendering on EEGO/Picco, KOReader Sync preserved
  while Bluetooth shuts down, auto-sleep no longer counts blocked activity, and
  dead-code cleanup.
- SDK: faster refresh after Gray3, grayscale overlay, SSD2677/UC8279C A4 LUT
  and driver updates, and Picco power-pin hold/release ordering.
- PaperDIY port reapplied; `HalStorage`, `AboutActivity` and `OtaUpdater`
  conflicts resolved while keeping the fork additions.
- Patches regenerated against the new pins and verified with `git apply
  --check`. Build 5.446.032 B (83,0% flash, 33,9% RAM). Full `make smoke`
  passed on this tree (25 steps, run `20261119-120845`).

### 2.0.0-9 — 2026-11-18

Synced with CrossPoint `b6b7a6c1` and FreeInk SDK `77ae8c75`.

- Upstream: dictionary page side buttons, font caches released after chapter
  builds, Recent opened-only option, OPDS redirect error message, EEGO A4
  auto-sleep/UID, Picco app-only upload and branch+hash versions.
- PaperDIY port reapplied; `cleanNextRefresh`, the About row count and the
  A+B chord suppression resolved against the new upstream code.
- PM1: shared I²C lock, one-time bus setup and a `BATTERY_POLL_MS` status cache
  prevent interleaved button/battery access from the loop and render tasks.
- `Display Refresh` removed from Settings; guides point to `Refresh Screen`
  under Controls > Power button > Short click and to `Refresh Frequency`.
- Spanish/Catalan/Valencian translations for the new Recent strings; CA/VA
  recovery hint now names `-ota.bin`.
- Build 5,446,272 B (83.0% flash, 33.9% RAM); 935 host tests, `paperdiy-test`
  build and 25-step hardware smoke passed (`20261118-132153`).

### 2.0.0-8 — 2026-11-16

Synced with CrossPoint `490813ff` and FreeInk SDK `3f3e4c1`.

- Upstream: power-button gesture disambiguation across soft restarts, misc
  reader/Home/WebDAV/font-download/web-server fixes, and CI flash/RAM stats.
- PaperDIY port reapplied over the new SDK; the PM1 pulse is normalized as a
  click (duration 0) and the wake click is not replayed to the app.
- Battery profile changes apply live from the UI and web, without a reboot,
  and persist in `settings.json` with validation and a kit fallback.
- Spanish `Display Refresh` translation.
- Build 5,445,184 B (83.0% flash, 33.9% RAM); 18 Python tests, 933 host tests,
  PaperDIY PMIC test and 25-step hardware smoke passed.
- Hardware: wake-click after A+B, SD hot-plug, profile persistence and the web
  change validated. Pending: visual battery-curve jump below ~90% and autonomy.

### 2.0.0-7 — 2026-11-15

Battery display fix on top of `2.0.0-6`. No upstream changes: still CrossPoint
`36b9430e` / FreeInk SDK `a8acebf`.

- The PM1 has no coulomb counter and charging voltage is not a usable state of
  charge. While USB is connected, the percentage stays at the last discharge
  value; it shows 100% when charging completes.
- After unplugging, the last value is held for about two minutes while the cell
  relaxes, then the discharge curve resumes.
- The last discharge percentage is stored in NVS, so it survives power-off and
  a boot while charging.
- The `BATHOLD` hook exists only in `paperdiy-test`, to exercise the hold path.
- Build 5,438,679 B (83.0% flash, 33.9% RAM); battery tests 5/5.
- Not covered: full `make smoke` and the deferred ghosting/sleep-wake review.

### 2.0.0-6 — 2026-11-15

Synced with CrossPoint `36b9430e` and FreeInk SDK `a8acebf`.

- EPD refresh improvements for all panels, TTF optimizations, XTC bit depth,
  previous-page chevron, and the earlier controls web grouping / `OptionPopup`
  scroll fixes.
- PaperDIY port reapplied over the new SDK; PSRAM policy and `GfxRenderer`
  refresh-window conflicts resolved.
- Battery: discharge log at `/battery-log.csv` (5-minute samples, 1 MB
  rotation), `CMD:BATLOG` serial dump, autonomous page-turn test mode, and a
  measured 1500 mAh 604050 curve (45.4 h / 5,448 pages; 4.10 V at rest = 100%).
- New **Settings > System > Battery profile**: Original kit (140 mAh) or
  Extended (1500 mAh). It only changes the percentage curve, not charging.
- PM1 battery reads serialized through the HAL and `About`.
- Build 5,438,295 B (83.0% flash, 33.9% RAM); battery tests 5/5.
- Basic hardware smoke passed (Home, reader, page turn, settings and the
  Extended battery profile), not the full `make smoke`. Ghosting visual review
  and sleep/wake remain pending.

### 2.0.0-5 — 2026-11-12

Maintenance release; no functional firmware changes.

- Fixed the license test for the vendored SDK and preserved it in the sync.
- Host tests 922/922; Python tests 15/15.
- Same firmware as `2.0.0-4` except for the version string.

### 2.0.0-4 — 2026-11-12

Synced with CrossPoint `fa17b9ca` (16 commits).

- **Controls** reorganized into submenus: Power button, Front buttons, Side
  buttons and Taps & gestures.
- **OPDS** moved to `File Transfer → OPDS Browser`; manage servers in
  `Settings → Connectivity → OPDS Servers`. It also appears on Home when the
  plugin system is off and a server is already saved.
- New **Show File Extensions** setting.
- **Reader**: bottom margin preserved with the progress bar, page counter on
  the last page, no hyphenation in headings, TTF advance rounding and PageLink
  reset to zero.
- **Stability**: screenshot rotation, plugin tokens after failed writes,
  WebDAV credentials, Basic auth in clipping sync, Hebrew/Arabic dictionary
  lookup and Home cover cache.
- Spanish translations and user-guide updates for the new paths.
- Build 5,432,192 B (82.8% flash, 33.9% RAM); 922/922 host tests; 25-step
  hardware smoke.

### 2.0.0-3 — 2026-11-10

Synced with CrossPoint `8276d518` (3 commits) and FreeInk SDK `6a208c0c`.

- Home renders the cover grid in a single refresh with a warm cache.
- TLS requests 2 KB records again, with a 16 KB fallback.
- SecureNet discards oversized `Content-Security-Policy` headers from GitHub
  instead of failing.
- SDK update for font downloads.
- Added `make smoke`: deterministic regression with EPUB/StarDict fixtures,
  OCR assertions, backup/restore and `--restore-hold`.
- Validated: boot, Home, A/B, reader with 9 page turns, OTA with no updates,
  font catalog and download/install, orientation, OPDS download/delete, USB
  MSC, BLE enable/scan and Calibre wireless server.
- Build 5,428,032 B (82.7% flash, 33.9% RAM); 914/914 host tests.

## Known limitations

- Real BLE remote pairing has not been validated.
- A full Calibre transfer and a full OTA update have not been repeated.
- Sleep/wake, idle current and the visual ghosting review are still pending
  (default fast refresh every 5 pages). The 604050 extended cell was measured
  in a drain test (45.4 h / 5,448 pages), but both battery curves still need
  validation in normal reading. The original 140 mAh kit cell keeps its
  original curve.
- Sync On Sleep has not been tried against a real CrossPoint Sync server.
- The latest full `make smoke` passed on the `177d0694` tree (25 steps, run
  `20261122-193337`); `2.0.0-11` only bumps the version and adds translations.
  The visual battery-curve jump still needs a battery below ~90%.

## Changelog completo (ES)

### 2.1.0-3 — 2026-11-30

Sincronización con CrossPoint `20128df0` (4 commits desde `dd86a5ec`, sigue en
la versión 2.1.0) y FreeInk SDK `de19f154` (sin cambios).

- Upstream: las fuentes integradas comparten sus tablas y guardan cada glifo en
  8 bytes (#4609, unos 266 KB menos de flash); los TXT y Markdown con UTF-8
  inválido abren con caracteres de sustitución y sus cachés se regeneran una
  vez (#4643); la barra del lector se pinta una sola vez si se abre durante el
  render de una página (#4584); los EPUB sin portada no se reintentan en cada
  visita a Home (#4600).
- PaperDIY: el bus del panel deja de usar G45 como OE; el XOE del panel sigue
  el rail EPD del M5PM1, y G45 es MCLK del conector FPC-I2S (M5GFX
  `a5fdf82`).
- Port PaperDIY reaplicado sin conflictos.
- Smoke PASS (25 pasos) en PaperDIY (`20261130-121754`) y Waveshare 3.97
  (`20261130-125000`).

### 2.1.0-2 — 2026-11-27

Sincronización con CrossPoint `dd86a5ec` (2 commits desde `a2b0d48b`, sigue en
la versión 2.1.0) y FreeInk SDK `de19f154` (sin cambios).

- Upstream: la reconstrucción del índice de la biblioteca mantiene abierta cada
  carpeta mientras recorre sus subcarpetas (#4603), y las definiciones de
  diccionario en texto plano usan el interlineado del lector (#4633).
- Port PaperDIY reaplicado sin conflictos.
- Smoke PASS (25 pasos) en PaperDIY (`20261127-200312`) y Waveshare 3.97
  (`20261127-201807`).

### 2.1.0-1 — 2026-11-26

Sincronización con CrossPoint `a2b0d48b` (versión 2.1.0; la numeración se
reinicia en 2.1.0-1) y FreeInk SDK `de19f154`.

- Upstream: fuentes incrustadas en el EPUB (`@font-face`, ajuste Publisher
  Fonts), render más rápido con PSRAM, reutilización del EPUB abierto, títulos
  largos en varias líneas en la biblioteca, BMP de 4 bits corregidos, iconos
  de cabecera alineados, menos flash (sin la lista de glifos Adobe ni features
  de FreeType sin uso), fix de registros TLS y rangos de descarga (#4576),
  errores de arranque de la SD clasificados, guardados y transferencias USB
  protegidos, barra de estado independiente en páginas con antialiasing, placa
  OnePage y traducciones en doce idiomas.
- Port PaperDIY reaplicado. El fork usa ahora las cadenas ES/CA/VA de upstream
  donde upstream las traduce y solo conserva las del perfil de batería.
- Las cachés de secciones y de fuentes incrustadas cambian de versión: cada
  libro reconstruye su caché una vez.
- Smoke PASS (25 pasos) en PaperDIY (`20261126-203815`) y Waveshare 3.97
  (`20261126-193226`).

### 2.0.0-12 — 2026-11-24

Sincronización con CrossPoint `92e8714a`, FreeInk SDK `995d9bd5` más su `main`
hasta `a7eb4cc` y M5GFX 0.3.0. Primera release que también se publica para la
Waveshare ESP32-S3-ePaper-3.97 (imágenes aparte, no en M5Burner).

- PaperDIY: A/B vuelven a mover la selección en los catálogos OPDS de varias
  páginas y A en la primera entrada abre la búsqueda; el teclado en pantalla
  recorre todas las teclas con A/B; el login OPDS solo va al servidor
  configurado.
- Upstream: fuente personalizada para la interfaz, estilos de fuentes
  vectoriales por nombre de fichero, caché de prefijos TTF, carpetas de
  diccionario con nombres largos, cajas sombreadas legibles, cabecera compacta
  de Home, errores al descargar plugins y luz frontal apagada antes al dormir.
- Las releases adjuntan `LICENSE`; `NOTICE` registra los pines del sync.

### 2.0.0-11 — 2026-11-22

Sincronización con CrossPoint `177d0694` y FreeInk SDK `995d9bd5`.

- Upstream: Sync On Sleep (opcional, desactivado por defecto), sincronización
  de sesiones de lectura y marcadores con servidores CrossPoint Sync, soporte
  de escrituras índicas sin HarfBuzz, reloj y batería normalizados en los temas,
  progreso de lectura en Lyra, navegación de plugins en la WebUI, nombre del
  fichero en el popup del explorador, renombrar en la web conserva la
  extensión, la imagen de sleep se limpia al sustituirla y fixes de recortes y
  BMP.
- SDK: nueva placa Seeed reTerminal E1001, lectura de la SD con límite de
  tamaño y mejoras de refresco en modo oscuro y UC8279C A4. Sin cambios
  previstos en PaperDIY.
- Port PaperDIY reaplicado. La comprobación de batería del Wi-Fi al dormir usa
  la presentación de batería de PaperDIY y el menú del lector sigue limpiando
  la página de debajo con un refresco de limpieza.
- Traducciones ES/CA/VA de Sync On Sleep.
- Parches regenerados contra los pines nuevos y verificados con `git apply
  --check`. Build 5.528.960 B (84,3 % flash, 34,1 % RAM). `make smoke`
  completo sobre este árbol (25 pasos, run `20261122-193337`).

### 2.0.0-10 — 2026-11-19

Sincronización con CrossPoint `209cb53a` y FreeInk SDK `634a3f8c`.

- Upstream: render full-tone de imágenes en EEGO/Picco, KOReader Sync
  conservado al apagar Bluetooth, auto-sleep sin contar tiempo bloqueado y
  limpieza de código muerto.
- SDK: refresco más rápido tras Gray3, overlay de grises, LUTs/drivers
  SSD2677 y UC8279C A4 y orden hold/release de pines en Picco.
- Port PaperDIY reaplicado; conflictos de `HalStorage`, `AboutActivity` y
  `OtaUpdater` resueltos conservando las adiciones del fork.
- Parches regenerados contra los pines nuevos y verificados con `git apply
  --check`. Build 5.446.032 B (83,0 % flash, 33,9 % RAM). `make smoke`
  completo sobre este árbol (25 pasos, run `20261119-120845`).

### 2.0.0-8 — 2026-11-16

Sincronización con CrossPoint `490813ff` y FreeInk SDK `3f3e4c1`.

- Upstream: desambiguación de gestos del botón power en reinicios suaves,
  arreglos varios de lector, Home, WebDAV, descarga de fuentes y servidor web,
  y stats de flash/RAM en CI.
- Port de PaperDIY reaplicado sobre el SDK nuevo; el pulso del PM1 se normaliza
  como click (duración 0) y el click que despierta no se reenvía a la app.
- El perfil de batería se aplica en caliente desde la UI y la web, sin
  reinicio, y persiste en `settings.json` con validación y fallback al kit.
- Traducción española de `Display Refresh`.
- Build 5.445.184 B (83,0 % flash, 33,9 % RAM); 18 tests Python, 933 host, test
  PMIC PaperDIY y smoke de hardware de 25 pasos.
- Hardware: wake-click tras A+B, SD en caliente, persistencia del perfil y
  cambio web validados. Pendiente: salto visual de la curva con batería <90 %
  y autonomía.

### 2.0.0-7 — 2026-11-15

Corrección de la presentación de batería sobre `2.0.0-6`. Sin cambios upstream:
sigue CrossPoint `36b9430e` / FreeInk SDK `a8acebf`.

- El PM1 no tiene coulomb counter y la tensión de carga no sirve para estimar
  el estado de carga. Mientras hay USB, el porcentaje se queda en el último
  valor de descarga; al completar la carga muestra 100 %.
- Tras desenchufar, mantiene el último valor unos 2 min mientras la celda se
  relaja y después vuelve a la curva de descarga.
- El último porcentaje de descarga se guarda en NVS, así que sobrevive al
  apagado y a un arranque mientras carga.
- El hook `BATHOLD` solo existe en `paperdiy-test`, para probar la retención.
- Build 5.438.679 B (83,0 % flash, 33,9 % RAM); tests de batería 5/5.
- No cubierto: `make smoke` completo ni la revisión diferida de ghosting y
  sleep/wake.

### 2.0.0-6 — 2026-11-15

Sincronización con CrossPoint `36b9430e` y FreeInk SDK `a8acebf`.

- Mejoras de refresco EPD para todos los paneles, optimizaciones TTF,
  profundidad de bits XTC, chevron de página anterior y los fixes anteriores de
  Controles agrupados en la web y scroll de `OptionPopup`.
- Port de PaperDIY reaplicado sobre el SDK nuevo; conflictos resueltos en la
  política PSRAM y en las ventanas de refresco de `GfxRenderer`.
- Batería: log de descarga en `/battery-log.csv` (muestra cada 5 min, rotación
  a 1 MB), descarga por serie con `CMD:BATLOG`, modo de page-turning autónomo y
  curva medida de la 604050 de 1500 mAh (45,4 h / 5.448 páginas; 4,10 V en
  reposo = 100 %).
- Nuevo ajuste **Ajustes > Sistema > Perfil de batería**: `Kit original
  (140 mAh)` o `Extendida (1500 mAh)`. Solo cambia la curva del porcentaje, no
  la carga.
- Lecturas de batería del PM1 serializadas en la HAL y `About`.
- Build 5.438.295 B (83,0 % flash, 33,9 % RAM); tests de batería 5/5.
- Smoke básico de hardware OK (Home, lector, giro de página, ajustes y perfil
  Extendida), no el `make smoke` completo. Quedan pendientes la revisión visual
  de ghosting y sleep/wake.

### 2.0.0-5 — 2026-11-12

Mantenimiento; sin cambios funcionales de firmware.

- Corregido el test de licencias para el SDK vendorizado y preservado en el
  sync.
- Tests host 922/922 y tests Python 15/15.
- Mismo firmware que `2.0.0-4` salvo la cadena de versión.

### 2.0.0-4 — 2026-11-12

Sincronización con CrossPoint `fa17b9ca` (16 commits).

- **Controles** reorganizados en submenús: Botón de encendido, Botones
  frontales, Botones laterales y Toques y gestos.
- **OPDS** pasa a `Transferir archivos → Navegador OPDS`; los servidores se
  gestionan en `Ajustes → Conectividad → Servidores OPDS`. También aparece en
  Inicio si el sistema de plugins está desactivado y ya hay un servidor
  guardado.
- Nuevo ajuste **Mostrar extensiones de archivo**.
- **Lector**: margen inferior conservado con la barra de progreso, contador de
  página en la última página, sin división de palabras en títulos, redondeo de
  avances TTF y PageLink a cero.
- **Estabilidad**: rotación de capturas, tokens de plugin tras escrituras
  fallidas, credenciales WebDAV, Basic auth en clipping sync, marcas
  hebreas/árabes en el diccionario y caché de portadas del Home.
- Traducciones al español y guías actualizadas para las rutas nuevas.
- Build 5.432.192 B (82,8 % flash, 33,9 % RAM). Tests host 922/922; smoke de
  hardware 25 pasos.

### 2.0.0-3 — 2026-11-10

Sincronización con CrossPoint `8276d518` (3 commits) y FreeInk SDK `6a208c0c`.

- Home pinta la rejilla de portadas en un solo refresco con caché caliente.
- TLS vuelve a pedir registros de 2 KB con fallback a 16 KB.
- SecureNet descarta cabeceras `Content-Security-Policy` sobredimensionadas de
  GitHub en vez de fallar.
- Actualización del SDK para descargas de fuentes.
- Añadido `make smoke`: regresión determinista con fixtures EPUB/StarDict,
  aserciones OCR, backup/restore y `--restore-hold`.
- Validado: arranque, Home, A/B, lector con 9 page turns, OTA sin
  actualizaciones, catálogo y descarga/instalación de una fuente, orientación,
  OPDS con descarga y borrado, USB MSC, BLE activado/escaneo y servidor Calibre
  inalámbrico.
- Build 5.428.032 B (82,7 % flash, 33,9 % RAM). Tests host 914/914.

## Limitaciones conocidas

- Emparejamiento real con mando BLE sin validar.
- Envío completo desde Calibre y actualización OTA completa sin repetir.
- Sleep/wake, consumo en reposo y revisión visual de ghosting siguen
  pendientes (el refresco rápido por defecto es cada 5 páginas). La 604050
  extendida se midió en una descarga real (45,4 h / 5.448 páginas), pero ambas
  curvas de batería siguen pendientes de validar en lectura normal. La celda
  original de 140 mAh conserva su curva original.
- Sync On Sleep no se ha probado contra un servidor CrossPoint Sync real.
- La última ejecución completa de `make smoke` pasó en el árbol de `177d0694`
  (25 pasos, run `20261122-193337`); `2.0.0-11` solo cambia la versión y añade
  traducciones. El salto visual de la curva sigue pendiente con batería por
  debajo del ~90 %.
