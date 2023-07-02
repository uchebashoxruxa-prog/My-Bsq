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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_ROTATE_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_ROTATE_H

#include <sys/mman.h>
#include <stdio.h>

#include "structures.h"
#include "tree_helpers.h"

// While rotations re basically the same, we keep them separate for ease of
// debugging. Swappers are used for deletion.

void rotate_right(tree_t* node);

void rotate_left(tree_t* node);

void left_rotate(tree_t* node);

void right_rotate(tree_t* node);

void swap_colors(tree_t* node_1, tree_t* node_2);

void swap_values(tree_t* node_1, tree_t* node_2);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_ROTATE_H
