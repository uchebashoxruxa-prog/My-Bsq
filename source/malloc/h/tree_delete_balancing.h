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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_DELETE_BALANCING_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_DELETE_BALANCING_H

#include <sys/mman.h>
#include <stdio.h>
#include <stdbool.h>

#include "structures.h"
#include "tree_rotate.h"
#include "tree_helpers.h"

// Functions for fixing the color violations after node removal.
void fix_r_r_no_red_uncle(tree_t* node, tree_t* parent, tree_t* granny);
void fix_red_red(tree_t* node);
void fix_d_b_red_nephew(tree_t* sibling, tree_t* parent, bins_t bins);
void fix_d_b_red_bro(tree_t* node, tree_t* sibling, tree_t* parent);
void fix_double_black(tree_t* node);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_DELETE_BALANCING_H
