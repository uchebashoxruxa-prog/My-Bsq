#ifndef MY_BSQ_SOURCE_BSQ_H_READ_FILE_H
#define MY_BSQ_SOURCE_BSQ_H_READ_FILE_H

#include <unistd.h>   // read
#include <stdbool.h>  // bool
#include <stdlib.h>   // malloc

#include "structures.h"      // dimensions, string
#include "my_stdio.h"        // my_printf, my_perror
#include "get_dimensions.h"  // get_dimensions
#include "bit_matrix.h"      // bit_matrix_initialize
#include "print_bitmap.h"    // print_bit_map

// Reads and compresses file into memory.
struct bit_matrix* read_file(int file_descriptor);

#endif  // MY_BSQ_SOURCE_BSQ_H_READ_FILE_H
