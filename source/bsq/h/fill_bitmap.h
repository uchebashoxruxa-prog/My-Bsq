#ifndef MY_BSQ_SOURCE_BSQ_H_FILL_BITMAP_H
#define MY_BSQ_SOURCE_BSQ_H_FILL_BITMAP_H

#include "structures.h"  // dimensions, string
#include "my_stdio.h"    // my_printf, my_perror

// Fills the map with the data from the buffer.
void fill_bit_map(struct bit_matrix* map, struct string buffer,
                  uint32_t read_amount);

#endif  // MY_BSQ_SOURCE_BSQ_H_FILL_BITMAP_H
