/**
*    A hardware abstraction layer (HAL) for SPI on the Pi Pico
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
#include "hardware/spi.h"
#include "hardware/dma.h"
#include "hardware/gpio.h"
#include "hal/spi.h"
#include "hal/pins.h"

static int tx_dma_channel;

void spi_initialize() {
    // SPI1 is the Screen
    spi_init(spi1, 10000000); //10 MHz

    // SPI0 is the SD Card 
    spi_init(spi0, 1000000); //1 MHz 

    /*********
    * Screen *
    *********/
    gpio_set_function(SCREEN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(SCREEN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(SCREEN_CLK, GPIO_FUNC_SPI);

    gpio_init(SCREEN_CS);
    gpio_set_dir(SCREEN_CS, GPIO_OUT);
    gpio_put(SCREEN_CS, 1);
 
    gpio_init(SCREEN_DC);
    gpio_set_dir(SCREEN_DC, GPIO_OUT);
    gpio_put(SCREEN_DC, 0); 
    
    gpio_init(SCREEN_LED);
    gpio_set_dir(SCREEN_LED, GPIO_OUT);
    gpio_put(SCREEN_LED, 1);

    gpio_init(SCREEN_RESET);
    gpio_set_dir(SCREEN_RESET, GPIO_OUT);
    gpio_put(SCREEN_RESET, 1);
  
    // DMA Configuration for Screen

    // Get rid of and recieved data
    while(spi_is_readable(spi1)) {
        (void) spi_get_hw(spi1)->dr;
    }

    tx_dma_channel = dma_claim_unused_channel(true);

    /**********
    * SD Card *
    **********/
    gpio_set_function(SD_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(SD_MISO, GPIO_FUNC_SPI);
    gpio_set_function(SD_CLK, GPIO_FUNC_SPI);

    gpio_init(SD_CS);
    gpio_set_dir(SD_CS, GPIO_OUT);
    gpio_put(SD_CS, 1);

}

int spi_write_cmd(spi_inst_t *spi, const uint8_t src, uint pins) {
    gpio_put(pins, 0);
    if (spi_write_blocking(spi, &src, 1) == 1) {
        gpio_put(pins, 1);
        printf("\n[SPI]: Command Sent Successfully");
        return 0;
    } else {
        gpio_put(pins, 1);
        printf("\n[SPI]: Failed to write to SPI. Device may be busy.");
        return 1;
    }
}

void spi_write_data(uint8_t *src, const uint count) {
    dma_channel_config config = dma_channel_get_default_config(tx_dma_channel);

    channel_config_set_transfer_data_size(&config, DMA_SIZE_8);
    channel_config_set_read_increment(&config, true);
    channel_config_set_write_increment(&config, false);
    channel_config_set_dreq(&config, spi_get_dreq(spi1, true));

    gpio_put(SCREEN_CS, 0);
    gpio_put(SCREEN_DC, 1);

    dma_channel_configure(
        tx_dma_channel,
        &config, 
        &spi_get_hw(spi1)->dr,
        src,
        count,
        true
    );

    dma_channel_wait_for_finish_blocking(tx_dma_channel);

    // DMA finishing means the last value was queued. Wait and check.
    while (spi_is_busy(spi1)) {
        tight_loop_contents();
    }

    // Discarding recieved Data
    while (spi_is_readable(spi1)) {
        (void) spi_get_hw(spi1)->dr;
    }

    gpio_put(SCREEN_DC, 0);
    gpio_put(SCREEN_CS, 1);

    printf("\n[SPI]: Data Sent Successfully");
}

void spi_deinitialize() {
    dma_channel_unclaim(tx_dma_channel);
    spi_deinit(spi0);
    spi_deinit(spi1);

    printf("\n[SPI]: Successfully Deinitialized");
}


