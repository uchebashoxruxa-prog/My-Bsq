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

#ifndef MY_BSQ_SOURCE_MALLOC_H_BINS_H
#define MY_BSQ_SOURCE_MALLOC_H_BINS_H

#include <sys/mman.h>
#include <stdio.h>
#include <assert.h>

#include "structures.h"
#include "tree_initialize.h"
#include "next_fit.h"

// Creates a chunk for small allocations.
void* create_bins();

// Checks whether tree hasn't overgrown.
int check_tree_size();

// Adds node to the tree.
void* add_node(uint16_t size);

#endif  // MY_BSQ_SOURCE_MALLOC_H_BINS_H
