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
#include "hal/debug.h"

#ifndef SCREEN_H
#define SCREEN_H

#define PIXEL_CHUNK_BYTES 512

/*
*
* Initalizes the display and configures its default settings.
*
*/
void init_display();

/*
*
* Sets the column and page address of the window.
*
* @param x0         The X coordinate starting the window
* @param y0         The Y coordinate starting the window
* @param x1         The X coordinate ending the window
* @param y1         The Y coordinate ending the window
*
*/
void set_address_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);

/*
*
* Draws a single pixel on the screen. It is not very efficient when trying to write multiple pixels.
*
* @param x          The X coordinate of the pixel
* @param y          The Y coordinate of the pixel
* @param rgb565     The color to make the pixel, in the rgb565 format
*
* @returns 0 upon success, 1 upon failure
*
*/
int draw_pixel(uint16_t x, uint16_t y, uint16_t rgb565);

/*
*
* Draws a line of a user specified color and thinkness on the screen
* by connecting the best route between two points.
*
* @param x0         The X coordinate starting the line
* @param y0         The Y coordinate starting the line
* @param x1         The X coordinate ending the line
* @param y1         The Y coordinate ending the line
* @param rgb565     The color of the line in rgb565 format
* @param thickness  The thickness to make the line
*
* @returns 0 upon success, 1 upon failure
*
*/
int draw_line(uint16_t x0, uint16_t y0,
              uint16_t x1, uint16_t y1,
              uint16_t rgb565, uint16_t thickness);

/*
*
* Draws and fills a rectangle with a specific color.
*
* @param x0        The X coordinate starting the rectangle
* @param y0        The Y coordinate starting the rectangle
* @param x1        The X coordinate ending the rectangle
* @param y1        The Y coordinate ending the rectangle
* @param rgb565    The color to make the rectangle, in the rbg565 format   
*
* @returns 0 upon success, 1 upon failure
*
*/
int fill_rect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t rgb565);

#endif                                                                                                                                                                                                                                         
