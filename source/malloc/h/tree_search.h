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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_SEARCH_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_SEARCH_H

#include <sys/mman.h>
#include <stdio.h>

#include "structures.h"

// These find the node and its neighbors in the arena.
// Used for coalescion.

tree_t* find_node(bins_t bins, tree_t* root, void* pointer);

void find_left_neighbor(bins_t bins, tree_t* root, void* pointer,
                        ptrdiff_t* difference, tree_t** left_neighbor);

void find_right_neighbor(bins_t bins, tree_t* root, void* pointer,
                         ptrdiff_t* difference, tree_t** right_neighbor);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_SEARCH_H
