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

#ifndef MY_BSQ_SOURCE_MALLOC_H_HELPERS_H
#define MY_BSQ_SOURCE_MALLOC_H_HELPERS_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "my_malloc.h"
#include "my_calloc.h"
#include "my_realloc.h"
#include "my_free.h"

// Functions that were used for testing during development.

int memory_check(void* pointer, int size);

void memory_test(int times);

void calloc_test();
void malloc_test();
void realloc_test();

// Useful for pmap and ptrace.
void hang_up();

void test_my_malloc();

// Fills the array with pointers to allocations occasionally freeing them.
void hit_or_miss(char** array);

#endif  // MY_BSQ_SOURCE_MALLOC_H_HELPERS_H
