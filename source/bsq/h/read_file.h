#ifndef MY_BSQ_SOURCE_BSQ_H_READ_FILE_H
#define MY_BSQ_SOURCE_BSQ_H_READ_FILE_H

#include <unistd.h>   // read
#include <stdbool.h>  // bool
#include <stdlib.h>   // malloc

#include "structures.h"     // dimensions, string
#include "my_stdio.h"       // my_printf
#include "get_dimensions.h" // get_dimensions

void read_file(int file_descriptor);

#endif  // MY_BSQ_SOURCE_BSQ_H_READ_FILE_H
