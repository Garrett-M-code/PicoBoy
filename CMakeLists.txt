cmake_minimum_required(VERSION 3.13)

# Specifying compilation settings
set(PICO_PLATFORM rp2040 CACHE STRING "Pico platform")
set(PICO_BOARD pico CACHE STRING "Pico board")
set(PICO_COMPILER pico_arm_cortex_m0plus_gcc CACHE STRING "Pico compiler")
set(PICO_GCC_TRIPLE arm-none-eabi CACHE STRING "GCC target triple")
set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type")


# initialise the SDK based on PICO_SDK_PATH
# note: this must happen before project()
include(pico_sdk_import.cmake)

project(picoboy)

# initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# rest of your project

add_executable(picoboy
    ${CMAKE_CURRENT_LIST_DIR}/src/menu/main.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/menu/menu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/menu/pause.c

    ${CMAKE_CURRENT_LIST_DIR}/src/dvrs/main.c
    ${CMAKE_CURRENT_LIST_DIR}/src/dvrs/screen.c
    ${CMAKE_CURRENT_LIST_DIR}/src/dvrs/sound.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/dvrs/storage.c

    ${CMAKE_CURRENT_LIST_DIR}/src/hal/i2s.c
    ${CMAKE_CURRENT_LIST_DIR}/src/hal/spi.c
    ${CMAKE_CURRENT_LIST_DIR}/src/hal/gpio.c
    ${CMAKE_CURRENT_LIST_DIR}/src/hal/debug.c

#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/gb/main.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/gb/apu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/gb/cpu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/gb/ppu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/gb/rom.c

#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/nes/main.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/nes/apu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/nes/cpu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/nes/ppu.c
#    ${CMAKE_CURRENT_LIST_DIR}/src/emu/nes/rom.c

)

pico_generate_pio_header(picoboy ${CMAKE_CURRENT_LIST_DIR}/src/hal/i2s_tx.pio)

target_include_directories(picoboy PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/inc
)

# Add pico_stdlib library which aggregates commonly used features
target_link_libraries(picoboy PRIVATE 
    pico_stdlib 
    hardware_spi 
    hardware_dma 
    hardware_gpio
    hardware_pio
    hardware_clocks
)

# Adding communication over USB instead of UART
pico_enable_stdio_usb(picoboy 1)
pico_enable_stdio_uart(picoboy 0)

# create map/bin/hex/uf2 file in addition to ELF.
pico_add_extra_outputs(picoboy)
