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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_PRINT_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_PRINT_H

#include <stdio.h>
#include <math.h>

#include "structures.h"

// Print out the tree and its height for debugging.

int tree_height(tree_t* root);

void print_node(tree_t* node);

void print_tree(int size);

void print_height();

void sort_by_offset(tree_t** array, int size);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_PRINT_H
