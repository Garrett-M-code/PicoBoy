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
#include "hal/i2s.h" 
#include "hal/pins.h"
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "i2s_tx.pio.h"

static PIO pio;
static uint sm;
static uint offset;
static bool tx_started;

static int tx_dma_channel;
static dma_channel_config config;

const uint SERIAL_BAUD = 115200;

void i2s_init() {
    // Find a free PIO to claim
    bool flag = pio_claim_free_sm_and_add_program(&i2s_tx_program, &pio, &sm, &offset);

    if (!flag) {
        printf("\n[I2S]: Failed to claim a PIO port");
    }

    // Configuring the PIO port
    pio_gpio_init(pio, AMP_BCLK);
    pio_gpio_init(pio, AMP_LRCLK);
    pio_gpio_init(pio, AMP_DIN);
    
    pio_sm_config sm_config = i2s_tx_program_get_default_config(offset);

    sm_config_set_out_pins(&sm_config, AMP_DIN, 1);
    sm_config_set_sideset_pins(&sm_config, AMP_BCLK);
    
    // Left shifted MSB first
    sm_config_set_out_shift(&sm_config, false, true, 32);
    sm_config_set_fifo_join(&sm_config, PIO_FIFO_JOIN_TX);
   
    float clkdiv = (float)clock_get_hz(clk_sys) / 
                            (I2S_SAMPLE_RATE *
                            I2S_BITS_PER_SAMPLE *
                            I2S_CHANNELS *
                            I2S_CYCLES_PER_BIT);
    sm_config_set_clkdiv(&sm_config, clkdiv);

    pio_sm_init(pio, sm, offset, &sm_config);
    
    uint32_t mask = 
        (1u << AMP_DIN) |
        (1u << AMP_BCLK) |
        (1u << AMP_LRCLK);

    pio_sm_set_pindirs_with_mask(pio, sm, mask, mask);
    pio_sm_set_pins_with_mask(pio, sm, 0, mask);

    // Start at the program's public entry
    pio_sm_exec (
        pio, sm,
        pio_encode_jmp(offset + i2s_tx_offset_entry_point)
    );

    // Configuring DMA
    tx_dma_channel = dma_claim_unused_channel(true);
    config = dma_channel_get_default_config(tx_dma_channel);

    channel_config_set_transfer_data_size(&config, DMA_SIZE_32);
    channel_config_set_read_increment(&config, true);
    channel_config_set_write_increment(&config, false);
    channel_config_set_dreq(&config, pio_get_dreq(pio, sm, true));

    tx_started = false;
  
    printf("\n[I2S]: Initialization Done");
}

int i2s_send_data(const uint32_t *stereo_frames, size_t frame_count) {

    if (frame_count == 0) {
        return 0;
    }

    dma_channel_configure(
        tx_dma_channel,
        &config,
        &pio->txf[sm],
        stereo_frames,
        frame_count,
        true
    );

    if(!tx_started) {
        pio_sm_set_enabled(pio, sm, true);
        tx_started = true;
    }

    dma_channel_wait_for_finish_blocking(tx_dma_channel);

    printf("\n[I2S]: Data Sent");

    return 0;
}

uint32_t pack_frame(int16_t left, int16_t right) {
    return ((uint32_t)(uint16_t)left << 16) | (uint32_t)(uint16_t)right;

}

void i2s_deinit() {
    dma_channel_abort(tx_dma_channel);

    pio_sm_set_enabled(pio, sm, false);
    pio_sm_clear_fifos(pio, sm);


    dma_channel_unclaim(tx_dma_channel);
    pio_remove_program_and_unclaim_sm(&i2s_tx_program, pio, sm, offset);
    tx_started = false;
}
