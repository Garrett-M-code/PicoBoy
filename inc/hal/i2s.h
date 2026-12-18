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
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "i2s_tx.pio.h"

#ifndef I2S_H
#define I2S_H

#define I2S_SAMPLE_RATE         48000
#define I2S_BITS_PER_SAMPLE     16
#define I2S_CHANNELS            2
#define I2S_CYCLES_PER_BIT      2

/*
*
* Initializes the I2S communication via PIO.
*
*/
void i2s_init();

/*
*
* Sends data through DMA and a FIFO buffer to PIO.
*
* @param *stereo_frames     A pointer to the stero_frame data
* @param frame_count        The number of frames to be sent via DMA
*
* @returns 0 for success, 1 for error.
*
*/
int i2s_send_data(const uint32_t *stereo_frames, size_t frame_count);

/*
*
* Packs 1 frame (left & right) for I2S.
*
* @param left           The data for the left channel
* @param rigth          The data for the right channel
*
* @returns the full frame, ready to be sent
*
*/
uint32_t pack_frame(int16_t left, int16_t right);

/*
*
* Deinitializes the I2S communication protocol.
*
*/
void i2s_deinit();

#endif
