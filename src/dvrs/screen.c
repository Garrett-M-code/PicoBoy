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
#include "dvrs/ili9341.h"
#include "dvrs/screen.h"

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
}

void init_display() {
    uint8_t rgb565 = ILI9341_PARAM_1_SOFT_START_CONTROL_BITS;
    uint8_t orientation = ILI9341_PARAM_1_ROTATE_90;

    // Hardware Reset
    gpio_state(SCREEN_RESET, 0);
    sleep_ms(10);
    gpio_state(SCREEN_RESET, 1);

    // Software Reset
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_SOFTWARE_RESET, SCREEN_CS);
    sleep_ms(5);
    
    // Sleep Out Command
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_SLEEP_OUT, SCREEN_CS);
    sleep_ms(120);
   
    // Define Pixel Format (RGB565)
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_PIXEL_FORMAT_SET, SCREEN_CS);
    spi_write_data(&rgb565, 1);

    // Define Orientation
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_MEMORY_ACCESS_CONTROL, SCREEN_CS);
    spi_write_data(&orientation, 1);

    // Normal Display Mode On
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_NORMAL_DISPLAY_MODE_ON, SCREEN_CS);
    // Display On
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_DISPLAY_ON, SCREEN_CS);
    sleep_ms(5);
}

void draw_pixel(uint16_t x, uint16_t y, uint16_t rgb565) {
    uint8_t pixel[2] = {
        (uint8_t) (rgb565 >> 8),
        (uint8_t) (rgb565 & 0xFF)
    };

    set_address_window(x, y, x, y);
    spi_write_cmd(spi1, (uint8_t) ILI9341_CMD_MEMORY_WRITE, SCREEN_CS);
    spi_write_data(pixel, 2);
}

int draw_line() {
	return 0;
}

int fill_rect() {
	return 0;
}

