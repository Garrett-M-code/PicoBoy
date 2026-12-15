/**
*    A hardware abstraction layer (HAL) for GPIO on the Pi Pico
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
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include "dvrs/pins.h"

#ifndef GPIO_H
#define GPIO_H

/*
*
* HAL for switching the GPIO state of a pin
*
* @param gpio       The GPIO pin to be referenced
* @param value      The state to switch the pin to (0 or 1)
*
*/
void gpio_state(uint gpio, bool value);

#endif
