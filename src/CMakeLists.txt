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

project(my_project)

# initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# rest of your project

add_executable(hello_world
    hello_world.c
)

# Add pico_stdlib library which aggregates commonly used features
target_link_libraries(hello_world pico_stdlib)

# create map/bin/hex/uf2 file in addition to ELF.
pico_add_extra_outputs(hello_world)
