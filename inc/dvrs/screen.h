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
#include "dvrs/ili9341.h"
#include "hal/pins.h"
#include "hal/spi.h"
#include "hal/gpio.h"

#ifndef SCREEN_H
#define SCREEN_H

void set_address_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

void init_display();

void draw_pixel(uint16_t x, uint16_t y, uint16_t rgb565);

int draw_line();

int fill_rect();

#endif                                                                                                                                                                                                                                         
