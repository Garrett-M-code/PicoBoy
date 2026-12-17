/**
*    A hardware abstraction layer (HAL) for I2S on the Pi Pico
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
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include "hardware/pio.h"

PIO pio;
uint sm;
uint offset;

const uint SERIAL_BAUD = 115200;

int i2s_init() {
    // Find a free PIO to claim
    bool flag = pio_claim_free_sm_and_add_program_for_gpio_range(, &pio, &sm, &offset,  , true);

    if (flag) {
        printf("\n[I2S]: Failed to claim a PIO port");
    }

    return 0;
}

int i2s_send_data() {
    return 0;
}

int i2s_deint() {
    
    pio_remove_program_and_unclaim_sm( , pio, sm, offset);
    return 0;
}
