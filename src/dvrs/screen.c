/**
*    Screen Driver for the ILI9341 Screen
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
#include "hal/pins.h"
#include "hal/spi.h"
#include "hal/gpio.h"
#include "hal/debug.h"
#include "dvrs/ili9341.h"
#include "dvrs/screen.h"

static uint8_t pixel_buffer[PIXEL_CHUNK_BYTES];

void init_display() {
    uint8_t rgb565 = ILI9341_PARAM_1_SOFT_START_CONTROL_BITS;
    uint8_t orientation = ILI9341_PARAM_1_ROTATE_90;

    // Hardware Reset
    gpio_state(SCREEN_RESET, 0);
    sleep_ms(10);
    gpio_state(SCREEN_RESET, 1);

    debug_printf("\n[SCREEN]: Hardware Reset Complete");

    // Software Reset
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_SOFTWARE_RESET, SCREEN_CS);
    sleep_ms(5);

    debug_printf("\n[SCREEN]: Software Reset Complete");
    
    // Sleep Out Command
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_SLEEP_OUT, SCREEN_CS);
    sleep_ms(120);
  
    // Define Pixel Format (RGB565)
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_PIXEL_FORMAT_SET, SCREEN_CS);
    spi_write_data(&rgb565, 1);


    // Define Orientation
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_MEMORY_ACCESS_CONTROL, SCREEN_CS);
    spi_write_data(&orientation, 1);

    debug_printf("\n[SCREEN]: Configuration Done");

    // Normal Display Mode On
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_NORMAL_DISPLAY_MODE_ON, SCREEN_CS);
    // Display On
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_DISPLAY_ON, SCREEN_CS);
    sleep_ms(5);

    debug_printf("\n[SCREEN]: Display On");
}

void set_address_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    // Sets the Data bit low (not accepting data)
    gpio_state(SCREEN_DC, 0);

    uint8_t data[4];

    // Collumn Range
    data[0] = x0 >> 8;
    data[1] = x0 & 0xFF;
    data[2] = x1 >> 8;
    data[3] = x1 & 0xFF;
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_COLUMN_ADDRESS_SET, SCREEN_CS);
    spi_write_data(data, 4);

    // Row Range
    data[0] = y0 >> 8;
    data[1] = y0 & 0xFF;
    data[2] = y1 >> 8;
    data[3] = y1 & 0xFF;
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_PAGE_ADDRESS_SET, SCREEN_CS);
    spi_write_data(data, 4);   

    debug_printf("\n[SCREEN]: The Address Window has be Set");
}


int draw_pixel(uint16_t x, uint16_t y, uint16_t rgb565) {
    uint8_t pixel[2] = {
        (uint8_t) (rgb565 >> 8),
        (uint8_t) (rgb565 & 0xFF)
    };

    set_address_window(x, y, x, y);
    if (!spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_MEMORY_WRITE, SCREEN_CS)) {
        spi_write_data(pixel, 2);

        debug_printf("\n[SCREEN]: Pixel Drawn");
        return 0;
    } else { 
        debug_printf("\n[SCREEN]: Pixel Drawing Failed");
        return 1;
    }
}

int draw_line(uint16_t x0, uint16_t y0,
              uint16_t x1, uint16_t y1,
              uint16_t rgb565, uint16_t thickness) {

    // Error checking
    if (thickness <= 0) {
        return 1;
    }

    uint16_t dx = (x1 >= x0) ? (x1 - x0) : (x0 - x1);
    uint16_t dy = (y1 >= y0) ? (y1 - y0) : (y0 - y1);
    int8_t sx = (x0 < x1) ? 1 : -1;
    int8_t sy = (y0 < y1) ? 1 : -1;
    int32_t error = dx - dy;

    int32_t brush_start = ((int32_t)thickness - 1) / 2;
    int32_t brush_end = (int32_t)thickness / 2;

    bool flag = 0;

    while (true) {
        for (int32_t by = brush_start; by <= brush_end; by++) {
            for (int32_t bx = brush_start; bx <= brush_end; bx++) {
                int32_t px = x0 + bx;
                int32_t py = y0 + by;

                if (((px >= 0) && (px < ILI9341_SCREEN_WIDTH)) && 
                    ((py >= 0) && (py < ILI9341_SCREEN_HEIGHT))) {
                    flag = flag || draw_pixel((uint16_t) px, (uint16_t) py, rgb565);
                }
            }
        }

        if ((x0 == x1) && (y0 == y1)) {
            break;
        }

        int32_t error2 = 2 * error;

        if (error2 > -dy) {
            error -= dy;
            x0 += sx;
        }

        if (error2 < dx) {
            error += dx;
            y0 += sy;
        }

    }

    if (!flag) {
        debug_printf("\n[SCREEN]: Line Drawn Successfully"); 
    
        return 0;

   } else {
        debug_printf("\n[SCREEN]: Line Drawing Failed");
        return 1;
   }
}

int fill_rect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t rgb565) {
    // Error checking
    if ((x1 < x0) || (y1 < y0)) {
        return 1;
    } else if ((x1 > ILI9341_SCREEN_WIDTH) || (y1 > ILI9341_SCREEN_HEIGHT)) {
        return 1; 
    }

    // Needed to figure out buffer size
	uint16_t length = y1 - y0 + 1;
    uint16_t width = x1 - x0 + 1;
    uint32_t count = length * width;

    // Consistent High/Low bytes
    uint8_t high = (uint8_t) (rgb565 >> 8);
    uint8_t low = (uint8_t) (rgb565 & 0xFF);

    for (size_t i = 0; i < PIXEL_CHUNK_BYTES; i+=2) {
        pixel_buffer[i] = high;
        pixel_buffer[i+1] = low;
    }

    set_address_window(x0, y0, x1, y1);

    if (!spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_MEMORY_WRITE, SCREEN_CS)) {
        
        // Since our buffer is 512 bytes max (256), this repeats the buffer to ensure all pixels are drawn
        while (count > 0) {
            uint32_t pixels_to_print = count;

            // Makes sure no more then max buffer size is printed
            if (pixels_to_print > PIXEL_CHUNK_BYTES / 2) {
                pixels_to_print = PIXEL_CHUNK_BYTES / 2;
            }

            size_t bytes_this_chunk = (size_t) pixels_to_print * 2;
        
            spi_write_data(pixel_buffer, bytes_this_chunk);

            count -= pixels_to_print;
        }

        debug_printf("\n[SCREEN]: Rectangle Drawn Successfully"); 
    
        return 0;

   } else {
        debug_printf("\n[SCREEN]: Rectanlge Drawing Failed");
        return 1;
   }
}

