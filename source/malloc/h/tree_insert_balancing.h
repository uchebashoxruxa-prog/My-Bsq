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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_INSERT_BALANCING_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_INSERT_BALANCING_H

#include <sys/mman.h>
#include <stdio.h>

#include "structures.h"
#include "tree_rotate.h"

// Functions to balance the tree after node insertion.

void balancing(tree_t* root, tree_t* node);

tree_t* case_a(tree_t* node, tree_t* parent, tree_t* granny);

tree_t* case_b(tree_t* node, tree_t* parent, tree_t* granny);

tree_t* case_a_2(tree_t* node, tree_t* parent, tree_t* granny);

tree_t* case_b_2(tree_t* node, tree_t* parent, tree_t* granny);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_INSERT_BALANCING_H
