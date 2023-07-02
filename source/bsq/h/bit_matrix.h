#ifndef MY_BSQ_SOURCE_BSQ_H_BIT_MATRIX_H
#define MY_BSQ_SOURCE_BSQ_H_BIT_MATRIX_H

#include <stdbool.h>  // bool
#include <stdlib.h>   // malloc

#include "structures.h"      // dimensions, string
#include "my_stdio.h"        // my_printf, my_perror
#include "my_stdlib.h"       // my_div
#include "my_math.h"         // ceiling_divide
#include "fill_bitmap.h"     // fill_bit_map
#include "get_dimensions.h"  // print_dimensions

// Initializes the bit_matrix structure.
struct bit_matrix* bit_matrix_initialize(struct bit_matrix* map,
                                         struct dimensions dimensions);

#endif  // MY_BSQ_SOURCE_BSQ_H_BIT_MATRIX_H
