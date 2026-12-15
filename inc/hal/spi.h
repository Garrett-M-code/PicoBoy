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
#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/dma.h"
#include "dvrs/pins.h"

#ifndef SPI_H
#define SPI_H

/*
*
* HAL for initializing the SPI interfaces.
*
*/
void spi_initialize();

/*
*
* HAL for writing a command over SPI to a device.
*
* @param *spi       The pointer to the SPI interface (spi0 or spi1)
* @param *src       The pointer to the data (command) being sent
* @param len        The length of the command being send
*
* @returns          0 if worked properly, -1 if an error occured
*
*/
int spi_write_cmd(spi_inst_t *spi, const uint16_t *src, size_t len);

/*
*
* HAL for sending data over DMA instead of general SPI.
* This function is intended for use using spi0 for the screen.
*
* @param *src       The pointer to the data being sent
* @param count      The amount of data meant to be sent 
*
*/
void spi_write_date(uint16_t * src, const uint count);

/*
*
* HAL for deinitializing the SPI interfaces.
*
*/
void spi_deinitialize();

#endif
