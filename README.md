# BMP581 on Raspberry Pi Pico (C, Pico SDK)

Minimal C driver and example for the **Bosch BMP581** barometric sensor on Raspberry Pi Pico–family boards (RP2350B / RP2040) using the **Pico SDK** over I²C.

---

## Project Layout



```text
.
├── lib/
│   └── bmp581/          # driver (bmp581.c, bmp581.h, CMakeLists.txt)
├── bmp581_test.c        # example app (reads & prints temp/pressure)
├── CMakeLists.txt
└── pico_sdk_import.cmake
```



---

## Board Compatibility

- **RP2350B** (e.g., WeAct Studio RP2350B Core): use this repository **as-is** — clone → build → flash.
- **Other boards** (e.g., RP2040 / Raspberry Pi Pico): the driver in `lib/bmp581/` is **board-agnostic**.  
  Reuse the library and only adjust:
  - `bmp581_test.c` (pins/wiring, optional clock)
  - `CMakeLists.txt` (board name, stdio settings, SDK path)

**TL;DR**  
- RP2350B → build everything here.  
- Other boards → reuse `lib/` and tweak wiring/clock/CMake as needed.

---

## Hardware

- **MCU**: Raspberry Pi Pico family (tested on **RP2350B**)
- **Sensor**: Bosch **BMP581** (I²C mode)
- **I²C0 wiring (default)**  
  - SDA → **GP0**  
  - SCL → **GP1**  
  - 3V3 → VDD/VDDIO, GND → GND  
  - External pull-ups ~4.7 kΩ on SDA/SCL recommended
- **I²C address**  
  - `0x47` when SDO → GND  
  - `0x46` when SDO → VDDIO

---

## Prerequisites

- Pico SDK installed (via `PICO_SDK_PATH` or as a git submodule)
- CMake + Ninja/Make, GCC toolchain for Pico
- (Optional) VS Code + Raspberry Pi Pico extension

---

## Build & Flash

### Option A — use an existing Pico SDK (`PICO_SDK_PATH`)
```bash
export PICO_SDK_PATH=/path/to/pico-sdk
mkdir -p build && cd build
cmake -G Ninja ..
ninja
```
# Enter BOOTSEL mode and drag & drop the generated .uf2 to the RPI-RP2 drive


