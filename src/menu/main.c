/**
*    Main program and loader for the device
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
#include "hal/debug.h"

int main() {
    debug_init();

    debug_printf("\n[MAIN]: Starting Device");
    debug_printf("\n[MAIN]: Loading the drivers");

    init_systems();

    test_screen_draw_pixel();

    sleep_ms(1000);

    test_screen_draw_rect();

    sleep_ms(1000);

    test_screen_draw_line();

    sleep_ms(1000);

    test_temp_i2s();

    sleep_ms(100000);

    deinit_systems();

    return 0;
}

