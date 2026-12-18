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
#include "dvrs/screen.h"
#include "dvrs/sound.h"
#include "dvrs/storage.h"
#include "hal/spi.h"
#include "hal/debug.h"
#include "hal/i2s.h"

#ifndef MAIN_DRIVERS_H
#define MAIN_DRIVERS_H

/*
*
* Initializes all the major subsystems for hardware.
*
*/
void init_systems();

/*
*
* Deinitializes all the major subsystems for hardware.
*
*/
void deinit_systems();

/*
*
* Test the draw_pixel() function of the screen by make a black box.
*
*/
void test_screen_draw_pixel();

/*
*
* Tests the draw_line() function by drawing some lines.
*
*/
void test_screen_draw_line();

/*
*
* Tests the fill_rect() function by drawing an orange rectangle.
*
*/
void test_screen_draw_rect();

/*
*
* Tests some sound through I2S by outputting a sine wave.
*
*/
void test_temp_i2s();

#endif                                                                                                                                                                                                                                         
