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
#include <math.h>
#include "dvrs/main.h"
#include "dvrs/screen.h"
#include "dvrs/sound.h"
#include "dvrs/storage.h"
#include "hal/spi.h"
#include "hal/debug.h"
#include "hal/i2s.h"

void init_systems() {
    debug_printf("\n[DRIVER]: Starting System Initialization");

    spi_initialize();
    debug_printf("\n[DRIVER]: SPI Init Done");

    init_display();
    debug_printf("\n[DRIVER]: Screen Init Done");

    init_sound();
    debug_printf("\n[DRIVER]: Sound Init Done");

    debug_printf("\n[DRIVER]: Finished System Initialization");
}

void deinit_systems() {
    spi_deinitialize();
    i2s_deinit();
    debug_printf("\n[DRIVER]: All systems are deinitialized");
}

void test_screen_draw_pixel() {
    const uint16_t width = 80;
    const uint16_t height = 60;

    const uint16_t x0 = (240 - width) / 2;
    const uint16_t y0 = (320 - height) / 2;

    bool flag = false;

    for (uint16_t y = y0; y < y0 + height; ++y) {
        for (uint16_t x = x0; x < x0 + width; ++x) {
            flag = flag || draw_pixel(x, y, 0x0000);
        }
    }

    debug_printf("\n");

    if (!flag) {
        debug_printf("\n[DRIVER]: Pixel was printed successfully");
    } else {
        debug_printf("\n[DRIVER]: Drawing Pixel Test Failed");
    }

    debug_printf("\n");
}

void test_screen_draw_line() {
    const uint16_t rgb565 = 0x0000;
    const uint16_t thickness = 10;

    bool flag = 0;

    flag = flag || draw_line(90, 140, 90, 200, rgb565, thickness);
    flag = flag || draw_line(90, 140, 170, 140, rgb565, thickness);
    flag = flag || draw_line(90, 140, 170, 200, rgb565, thickness);
    flag = flag || draw_line(170, 200, 90, 90, rgb565, thickness);
   
    debug_printf("\n");

    if (!flag) {
        debug_printf("\n[DRIVER]: Printing Lines Test Success");
    } else {
        debug_printf("\n[DRIVER]: Printing Lines Test Failed");
    }

    debug_printf("\n");

}

void test_screen_draw_rect() {
    const uint16_t x0 = 90; 
    const uint16_t y0 = 140;
    const uint16_t x1 = 170;
    const uint16_t y1 = 200;

    const uint16_t rgb565 = 0xFCC0;
    
    debug_printf("\n");

    if (!fill_rect(x0, y0, x1, y1, rgb565)) {
        debug_printf("\n[DRIVER]: Rectangle was printed successfully");
    } else {
        debug_printf("\n[DRIVER]: Printing Rectangle Test Failed");
    }

    debug_printf("\n");
}

void test_temp_i2s() {
    // TODO: Delete This

    static uint32_t frame_buffer[4800];
    
    for (size_t i = 0; i < 4800; i++) {
        int16_t sample = (int16_t)(
            4000.0f * sinf(
                2.0f * 3.14159265f *
                1000 * i / 48000
            )
        );

        frame_buffer[i] = pack_frame(sample, sample);
    }
    
        
    i2s_send_data(frame_buffer, 4800);

    debug_printf("\n[DRIVER]: I2S test done");

}
