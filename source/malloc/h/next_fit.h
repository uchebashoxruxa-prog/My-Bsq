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

#ifndef MY_BSQ_SOURCE_MALLOC_H_NEXT_FIT_H
#define MY_BSQ_SOURCE_MALLOC_H_NEXT_FIT_H

#include <sys/mman.h>
#include <stdio.h>
#include <assert.h>

#include "structures.h"
#include "tree_insert.h"
#include "tree_insert_balancing.h"
#include "tree_initialize.h"

// Public structures for nodes encapsulation.
struct sweeping_pack
{
    tree_t* last_node;
    tree_t* last_allocation;
};

struct return_pack
{
    tree_t* fit;
    tree_t* new_node;
};

// Looks for good size fit.
tree_t* fit_sweep(struct sweeping_pack package, uint16_t size);

// Looks for empty spot for the tree node.
tree_t* new_node_sweep(struct sweeping_pack package);

// Quasi-next fit for bin. Linear search for size with heuristics.
struct return_pack find_fits(uint16_t size);

// Splits the fit node and fits in a new node.
void split_fit(struct return_pack package, uint16_t size);

#endif  // MY_BSQ_SOURCE_MALLOC_H_NEXT_FIT_H
