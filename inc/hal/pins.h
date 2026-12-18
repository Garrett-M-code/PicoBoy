/**
*    A file to specify the pins of all connected devices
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


/* Screen */                                                                                                                                                                                                                   
#ifndef PINS_SCREEN_H
#define PINS_SCREEN_H

#define SCREEN_CS       13
#define SCREEN_MOSI     11
#define SCREEN_MISO     12
#define SCREEN_CLK      10
#define SCREEN_DC       8
#define SCREEN_RESET    9
#define SCREEN_LED      7

#endif


/* Mico SD Card Reader */
#ifndef PINS_SD_H
#define PINS_SD_H

#define SD_CS       5
#define SD_MOSI     3
#define SD_CLK      2
#define SD_MISO     4

#endif


/* Amplifier */
#ifndef PINS_AMPLIFIER_H
#define PINS_AMPLIFIER_H

#define AMP_LRCLK   20
#define AMP_BCLK    19
#define AMP_DIN     18
#define AMP_GAIN    0
#define AMP_SD      0

#endif


/* Headphone Jack */
#ifndef PINS_HEADPHONES_H
#define PINS_HEADPHONES_H

#define HP_TIP      0 
#define HP_RING_1   0
#define HP_RING_2   0
#define HP_SLEVE    0

#endif


/* Controls */
#ifndef PINS_CONTROLS_H
#define PINS_CONTROLS_H

#define D_UP_BTN    0
#define D_DOWN_BTN  0
#define D_LEFT_BTN  0
#define D_RIGHT_BTN 0
#define A_BTN       0
#define B_BTN       0
#define START_BTN   0
#define SELECT_BTN  0
#define MENU_BTN    0

#endif



