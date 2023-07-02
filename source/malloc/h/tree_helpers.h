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

#ifndef MY_BSQ_SOURCE_MALLOC_H_TREE_HELPERS_H
#define MY_BSQ_SOURCE_MALLOC_H_TREE_HELPERS_H

#include <sys/mman.h>
#include <stdio.h>
#include <stdbool.h>

#include "structures.h"

// Various functions helping maintain the tree.

char is_left(tree_t* node);
tree_t* find_parent(tree_t* child);
tree_t* find_uncle(tree_t* nephew);
tree_t* find_sibling(tree_t* node);
// Moves one node under the other.
void move_down(tree_t* node, tree_t* new_parent);
bool has_red_child(tree_t* node);
void set_root(tree_t* node);
tree_t* get_record();
// Looks up tree node.
tree_t* find_root(tree_t* node);
char is_root(tree_t* node);
// Finds a node successor, used for removal.
tree_t* successor(tree_t* node);
tree_t* replace(tree_t* node);

// A couple of definitions for clarity.
#define BLACK 0
#define RED 1

#endif  // MY_BSQ_SOURCE_MALLOC_H_TREE_HELPERS_H
