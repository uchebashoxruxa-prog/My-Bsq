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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_INITIALIZE_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_INITIALIZE_H

#include <sys/mman.h>
#include <stdio.h>
#include <assert.h>

#include "structures.h"
#include "tree_insert.h"
#include "tree_insert_balancing.h"
#include "tree_print.h"
#include "tree_helpers.h"
#include "tree_delete.h"

// Sets the tree state in the last node.
void initialize_last_bin(tree_t* node);

// Initializes the binary search tree.
void initialize_tree();

// Initializes nodes of the tree.
void initialize_node(tree_t* bins, int i, int tree_size);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_INITIALIZE_H
