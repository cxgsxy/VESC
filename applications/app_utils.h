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

#ifndef APP_UTILS_H_
#define APP_UTILS_H_

#include "utils_math.h"
#include <math.h>

/**
 * Compute traction-control-adjusted current. Maps the RPM difference
 * between this ESC and the slowest ESC onto [current_base .. 0].
 *
 * @param rpm_diff      Absolute RPM difference (this ESC minus slowest).
 * @param tc_max_diff   Maximum RPM difference for full current reduction.
 * @param current_base  Desired current before TC adjustment.
 * @return Adjusted current (reduced toward 0 as diff approaches tc_max_diff).
 */
static inline float app_calc_traction_control(float rpm_diff, float tc_max_diff,
		float current_base) {
	return utils_map(rpm_diff, 0.0, tc_max_diff, current_base, 0.0);
}

#endif /* APP_UTILS_H_ */
