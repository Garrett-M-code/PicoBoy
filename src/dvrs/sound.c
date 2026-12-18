/**
*    Sound drivers for both the headphone jack and MAX98357A amplifier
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
#include "dvrs/sound.h"
#include "hal/pins.h"
#include "hal/i2s.h"
#include "hal/debug.h"

void init_sound() {
    i2s_init();

    debug_printf("\n[SOUND]: Sound initialized");
}

