# Octa16 PoC v0.1 — build kit for WLED 16.0.1

This folder is an overlay for the official WLED **v16.0.1** source tag. It does not replace
the original V0.1 ZIP, which stays unchanged as the baseline.

## What changed vs. the V0.1 ZIP
1. `usermods/octa16_swirl/octa16_swirl.cpp` — **unchanged** (byte-identical).
2. `usermods/octa16_swirl/library.json` — added `"libArchive": false`. WLED 16's usermod
   loader refuses to build any usermod without it (otherwise the linker drops the effect).
3. `platformio_override.ini` — the V0.1 file replaced the stock esp32dev build flags with only
   `${common.build_flags}`, which drops the ESP-IDF v4 flags and the mandatory
   `-DARDUINO_USB_CDC_ON_BOOT=0`. Now inherits them. Keeps the stock `audioreactive`
   usermod so the build matches the normal WLED ESP32 release, and adds an `esp32_eth`
   environment (Ethernet support, which Dig-Octa boards commonly use).

## Option A: build on your PC (VS Code + PlatformIO)
    git clone --depth 1 --branch v16.0.1 https://github.com/wled/WLED.git
    (copy everything in this folder into the WLED folder, merging usermods/)
    cd WLED
    npm ci
    pio run -e esp32dev        (Wi-Fi build)
    pio run -e esp32_eth       (Ethernet build)

Flash file: `.pio/build/esp32dev/firmware.bin` (or `esp32_eth`). Upload it on the board's
WLED page: Config > Security & Updates > Manual OTA update.

## Option B: build on GitHub
Push WLED v16.0.1 plus this overlay (including `.github/workflows/octa16-build.yml`) to a
repo; the Actions tab produces both .bin files as downloadable artifacts.
