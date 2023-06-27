#ifndef MY_BSQ_SOURCE_BSQ_H_BIT_MAP_H
#define MY_BSQ_SOURCE_BSQ_H_BIT_MAP_H

#include <stdbool.h>  // bool
#include <stdlib.h>   // malloc

#include "structures.h"     // dimensions, string
#include "my_stdio.h"       // my_printf, my_perror
#include "my_stdlib.h"      // my_div

void fill_bit_map(struct bit_matrix* map, struct string buffer,
                  uint32_t read_amount);

void print_bit_map(struct bit_matrix* map);

#endif  // MY_BSQ_SOURCE_BSQ_H_BIT_MAP_H
