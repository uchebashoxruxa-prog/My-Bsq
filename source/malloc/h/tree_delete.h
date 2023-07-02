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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_DELETE_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_DELETE_H

#include <sys/mman.h>
#include <stdio.h>
#include <stdbool.h>

#include "structures.h"
#include "tree_rotate.h"
#include "tree_helpers.h"
#include "tree_delete_balancing.h"

// Functions dealing with various cases of node removal.
void delete_node_case_a(tree_t* node, bins_t bins, tree_t* parent,
                        bool both_black);
void delete_node_case_b(tree_t* node, bins_t bins, tree_t* child,
                        tree_t* parent, bool both_black);
void delete_node(tree_t* node);

// Zeroes out the node.
void node_to_null(tree_t* node);

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_DELETE_H
