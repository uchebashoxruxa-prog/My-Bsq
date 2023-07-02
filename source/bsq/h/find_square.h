#ifndef MY_BSQ_SOURCE_BSQ_H_FIND_SQUARE_H
#define MY_BSQ_SOURCE_BSQ_H_FIND_SQUARE_H

#include <stdlib.h>  // malloc

#include "structures.h"  // dimensions, string

// Returns the size and lower-right coordinate of the first of the squares
// with the largest size.
struct largest_square find_square(struct bit_matrix* map);

#endif  // MY_BSQ_SOURCE_BSQ_H_FIND_SQUARE_H
