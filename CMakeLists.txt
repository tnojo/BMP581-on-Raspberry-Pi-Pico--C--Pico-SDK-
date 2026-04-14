cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()

set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)

if(EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

set(PICO_BOARD weact_studio_rp2350b_core CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(sensor_projects C CXX ASM)

pico_sdk_init()

# ===== libraries =====
add_subdirectory(lib/bmp581)
add_subdirectory(lib/bme280)

# ===== bmp581_test =====
add_executable(bmp581_test
    bmp581_test.c
)

pico_set_program_name(bmp581_test "bmp581_test")
pico_set_program_version(bmp581_test "0.1")

pico_enable_stdio_uart(bmp581_test 0)
pico_enable_stdio_usb(bmp581_test 1)

target_link_libraries(bmp581_test
    pico_stdlib
    hardware_spi
    hardware_i2c
    bmp581
)

target_include_directories(bmp581_test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_compile_definitions(bmp581_test PRIVATE
    PICO_STDIO_ENABLE_CRLF_SUPPORT=1
    PICO_PRINTF_SUPPORT_FLOAT=1
)

pico_add_extra_outputs(bmp581_test)

# ===== bme280_test =====
add_executable(bme280_test
    bme280_test.c
)

pico_set_program_name(bme280_test "bme280_test")
pico_set_program_version(bme280_test "0.1")

pico_enable_stdio_uart(bme280_test 0)
pico_enable_stdio_usb(bme280_test 1)

target_link_libraries(bme280_test
    pico_stdlib
    hardware_i2c
    bme280
)

target_include_directories(bme280_test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_compile_definitions(bme280_test PRIVATE
    PICO_STDIO_ENABLE_CRLF_SUPPORT=1
    PICO_PRINTF_SUPPORT_FLOAT=1
)

pico_add_extra_outputs(bme280_test)

# ===== bno_test =====
add_executable(bno_test
    bno_test.c
    lib/bno08x/bno08x.c
)

pico_set_program_name(bno_test "bno_test")
pico_set_program_version(bno_test "0.1")

pico_enable_stdio_uart(bno_test 0)
pico_enable_stdio_usb(bno_test 1)

target_link_libraries(bno_test
    pico_stdlib
    hardware_i2c
)

target_include_directories(bno_test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/lib/bno08x
)

target_compile_definitions(bno_test PRIVATE
    PICO_STDIO_ENABLE_CRLF_SUPPORT=1
    PICO_PRINTF_SUPPORT_FLOAT=1
)

pico_add_extra_outputs(bno_test)