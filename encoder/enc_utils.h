/*
	Copyright 2016 - 2026 Benjamin Vedder	benjamin@vedder.se

	This file is part of the VESC firmware.

	The VESC firmware is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    The VESC firmware is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef ENC_UTILS_H_
#define ENC_UTILS_H_

#include <stdint.h>
#include "timer.h"

/**
 * Compute the elapsed time since the last encoder update, clamped to [0, 1.0]s,
 * and reset the timestamp. Used at the top of every encoder routine to get a
 * safe filter timestep.
 */
static inline float enc_update_timestep(uint32_t *last_update_time) {
	float timestep = timer_seconds_elapsed_since(*last_update_time);
	if (timestep > 1.0) {
		timestep = 1.0;
	}
	*last_update_time = timer_time_now();
	return timestep;
}

#endif /* ENC_UTILS_H_ */
