/*Copyright (C) 2023 Timur Timak

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Affero General Public License as
published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public
License along with this program. If not, see
<https://www.gnu.org/licenses/>. */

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
#include "tree_print.h"

// The main function.
int main();

#endif  // MY_BSQ_SOURCE_BSQ_H_MAIN_H
