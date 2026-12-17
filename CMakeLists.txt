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
    src/menu/main.c
#    src/menu/menu.c
#    src/menu/pause.c

    src/dvrs/main.c
    src/dvrs/screen.c
#    src/dvrs/sound.c
#    src/dvrs/storage.c

#    src/hal/i2c.c
    src/hal/spi.c
    src/hal/gpio.c
    src/hal/debug.c

#    src/emu/gb/main.c
#    src/emu/gb/apu.c
#    src/emu/gb/cpu.c
#    src/emu/gb/ppu.c
#    src/emu/gb/rom.c

#    src/emu/nes/main.c
#    src/emu/nes/apu.c
#    src/emu/nes/cpu.c
#    src/emu/nes/ppu.c
#    src/emu/nes/rom.c

)

target_include_directories(picoboy PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/inc
)

# Add pico_stdlib library which aggregates commonly used features
target_link_libraries(picoboy PRIVATE 
    pico_stdlib 
    hardware_spi 
    hardware_dma 
    hardware_gpio
)

# Adding communication over USB instead of UART
pico_enable_stdio_usb(picoboy 1)
pico_enable_stdio_uart(picoboy 0)

# create map/bin/hex/uf2 file in addition to ELF.
pico_add_extra_outputs(picoboy)
