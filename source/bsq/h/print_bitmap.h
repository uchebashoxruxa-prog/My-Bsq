#ifndef MY_BSQ_SOURCE_BSQ_H_PRINT_BITMAP_H
#define MY_BSQ_SOURCE_BSQ_H_PRINT_BITMAP_H

#include <stdlib.h>  // malloc

#include "structures.h"  // dimensions, string
#include "my_stdio.h"    // my_printf, my_perror

// Prints the map with the largest square marked.
void print_bit_map(struct bit_matrix* map, struct largest_square pack);

#endif  // MY_BSQ_SOURCE_BSQ_H_PRINT_BITMAP_H
