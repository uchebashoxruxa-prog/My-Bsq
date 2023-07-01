#ifndef MY_BSQ_SOURCE_BSQ_H_PRINT_BITMAP_H
#define MY_BSQ_SOURCE_BSQ_H_PRINT_BITMAP_H

//#include <stdbool.h>  // bool
#include <stdlib.h>   // malloc

#include "structures.h"     // dimensions, string
#include "my_stdio.h"       // my_printf, my_perror
//#include "my_stdlib.h"      // my_div
//
void print_bit_map(struct bit_matrix* map, struct largest_square pack);

#endif  // MY_BSQ_SOURCE_BSQ_H_PRINT_BITMAP_H
