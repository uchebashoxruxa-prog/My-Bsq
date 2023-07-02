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

#ifndef MY_BSQ_SOURCE_MALLOC_H_MY_FREE_H
#define MY_BSQ_SOURCE_MALLOC_H_MY_FREE_H

#include <sys/mman.h>
#include <stdio.h>

#include "structures.h"
#include "tree_search.h"
#include "tree_delete.h"
#include "tree_print.h"

void call_munmap(void* pointer, size_t size);

void my_free(void* pointer);

size_t get_chunk_size(void* pointer);

size_t get_bin_size(void* pointer);

// Coalesces to the right.
char coalesce_right(void* pointer, bins_t bins, tree_t* node);

// Coalesces to the left.
char coalesce(void* pointer, bins_t bins, tree_t* node);

int free_bin(void* pointer);

#endif  // MY_BSQ_SOURCE_MALLOC_H_MY_FREE_H
