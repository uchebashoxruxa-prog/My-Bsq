/*Copyright (C) 2023 Timur Timak

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Affero General Public License as
published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public
License along with this program. If not, see
<https://www.gnu.org/licenses/>. */

#ifndef MY_BSQ_SOURCE_BSQ_H_FILL_BITMAP_H
#define MY_BSQ_SOURCE_BSQ_H_FILL_BITMAP_H

#include "structures.h"  // dimensions, string
#include "my_stdio.h"    // my_printf, my_perror

// Fills the map with the data from the buffer.
void fill_bit_map(struct bit_matrix* map, struct string buffer,
                  uint32_t read_amount);

#endif  // MY_BSQ_SOURCE_BSQ_H_FILL_BITMAP_H
