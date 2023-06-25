#ifndef MY_BSQ_SOURCE_BSQ_H_GET_COLUMNS_H
#define MY_BSQ_SOURCE_BSQ_H_GET_COLUMNS_H

#include <stdbool.h>  // bool
#include <stdint.h>   // uint16_t

#include "my_stdio.h"    // my_perror
#include "structures.h"  // dimensions, string

bool check_first_row(struct string buffer, uint16_t* columns_size,
                     uint16_t rows_number);

struct dimensions get_columns(struct string rows, struct string buffer);

#endif  // MY_BSQ_SOURCE_BSQ_H_GET_COLUMNS_H
