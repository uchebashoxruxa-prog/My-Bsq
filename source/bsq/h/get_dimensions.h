#ifndef MY_BSQ_SOURCE_BSQ_H_GET_DIMENSIONS_H
#define MY_BSQ_SOURCE_BSQ_H_GET_DIMENSIONS_H

#include <stdbool.h>  // bool
#include <stdint.h>   // uint16_t
#include <stdlib.h>   // malloc

#include "my_stdio.h"     // my_perror
#include "structures.h"   // dimensions, string
#include "get_columns.h"  // get_columns

bool rows_to_string(struct string rows, struct string buffer);

struct dimensions get_dimensions(struct string buffer);

void print_dimensions(struct dimensions dimensions);

#endif  // MY_BSQ_SOURCE_BSQ_H_GET_DIMENSIONS_H
