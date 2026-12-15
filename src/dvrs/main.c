/**
*    Controls for all the drivers on the device
*    Copyright (C) 2026  Garrett Moore
*
*    This program is free software: you can redistribute it and/or modify
*    it under the terms of the GNU General Public License as published by
*    the Free Software Foundation, either version 3 of the License, or
*    (at your option) any later version.
*
*    This program is distributed in the hope that it will be useful,
*    but WITHOUT ANY WARRANTY; without even the implied warranty of
*    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*    GNU General Public License for more details.
*
*    You should have received a copy of the GNU General Public License
*    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "dvrs/main.h"
#include "dvrs/screen.h"
#include "dvrs/sound.h"
#include "dvrs/storage.h"
#include "hal/spi.h"

void init_systems() {
    stdio_init_all();
    printf("Starting System Initialization...");

    spi_initialize();
    printf("SPI Init Done");

    init_display();
    printf("Screen Init Done");

    printf("Finished System Initialization...");
}

void deinit_systems() {
    spi_deinitialize();
    printf("All systems are deinitialized...");
}

