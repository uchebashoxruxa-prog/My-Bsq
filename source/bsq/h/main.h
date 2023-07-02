#ifndef MY_BSQ_SOURCE_BSQ_H_MAIN_H
#define MY_BSQ_SOURCE_BSQ_H_MAIN_H

// open
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>   // close
#include <stdbool.h>  // bool

#include "my_stdio.h"     // my_perror, my_printf
#include "read_file.h"    // read_file
#include "find_square.h"  // find_square

// The main function.
int main();

#endif  // MY_BSQ_SOURCE_BSQ_H_MAIN_H
