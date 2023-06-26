#ifndef MY_BSQ_SOURCE_BSQ_H_BIT_MAP_H
#define MY_BSQ_SOURCE_BSQ_H_BIT_MAP_H

#include <stdbool.h>  // bool
#include <stdlib.h>   // malloc

#include "structures.h"     // dimensions, string
#include "my_stdio.h"       // my_printf, my_perror

void fill_bit_map(struct bit_matrix* map, struct string buffer);

void print_bit_map(struct bit_matrix* map);

#endif  // MY_BSQ_SOURCE_BSQ_H_BIT_MAP_H
