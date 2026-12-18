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

PIO pio;
uint sm;
uint offset;

static int tx_dma_channel;
static dma_channel_config config;

const uint SERIAL_BAUD = 115200;

int i2s_init() {
    // Find a free PIO to claim
    bool flag = pio_claim_free_sm_and_add_program_for_gpio_range(
                        &i2s_tx_program, &pio, &sm, 
                        &offset, AMP_LRCLK,
                        3 , true);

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
    sm_config_set_out_shift(&sm_config, false, false, 32);
    sm_config_set_fifo_join(&sm_config, PIO_FIFO_JOIN_TX);
   
    // 48000 for 48KHz. Change that number for different 
    float clkdiv = (float)clock_get_hz(clk_sys) / (20.f * 32.0f * 48000);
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

    pio_sm_set_enabled(pio, sm, true);
    
    
    // Configuring DMA
    tx_dma_channel = dma_claim_unused_channel(true);
    config = dma_channel_get_default_config(tx_dma_channel);

    channel_config_set_transfer_data_size(&config, DMA_SIZE_16);
    channel_config_set_read_increment(&config, true);
    channel_config_set_write_increment(&config, false);
    channel_config_set_dreq(&config, pio_get_dreq(pio, sm, true));
  
    printf("\n[I2S]: Initialization Done");

    return 0;
}

int i2s_send_data() {
/*    
    dma_channel_configure(
        tx_dma_channel,
        &config,
        &,
        src,
        count,
        true

    );
*/
    return 0;
}

int i2s_deint() {
    dma_channel_unclaim(tx_dma_channel);
    pio_remove_program_and_unclaim_sm(&i2s_tx_program, pio, sm, offset);
    return 0;
}
