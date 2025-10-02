BMP581 on Raspberry Pi Pico (C, Pico SDK)

.
Project Layout

├─ lib/
│  └─ bmp581/          # driver (bmp581.c, bmp581.h, CMakeLists.txt)
├─ bmp581_test.c       # example application
├─ CMakeLists.txt
└─ pico_sdk_import.cmake


Board compatibility

Using an RP2350B board? You can use this repository as-is.

Using a different board (e.g., RP2040/Pico)? The lib/bmp581 driver is board-agnostic—feel free to reuse the library and adapt only the example (bmp581_test.c) and CMake settings for your board.

In short: RP2350B → clone and build everything. Other boards → reuse lib/ and adjust wiring/clock/CMake as needed.
