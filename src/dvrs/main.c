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
#include "dvrs/main.h"
#include "dvrs/screen.h"
#include "dvrs/sound.h"
#include "dvrs/storage.h"
#include "hal/spi.h"
#include "hald/debug.h"

void init_systems() {
    debug_printf("Starting System Initialization...");

    spi_initialize();
    debug_printf("SPI Init Done");

    init_display();
    debug_printf("Screen Init Done");

    debug_printf("Finished System Initialization...");
}

void deinit_systems() {
    spi_deinitialize();
    debug_printf("All systems are deinitialized...");
}

