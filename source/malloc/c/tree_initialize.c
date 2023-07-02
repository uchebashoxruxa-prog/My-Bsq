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

#include "tree_initialize.h"

void initialize_last_bin(tree_t* node)
{
    bins_t bins = get_bins();
    int tree_size = bins.tree_size;
    char arena_size = bins.arena_size;
    // Sets the tree growth count.
    (&bins.address[tree_size])->size = arena_size;
    // Offset of the root node.
    (&bins.address[tree_size])->offset = to_i(node);
    // Offset of the last node in the tree array for heuristics.
    (&bins.address[tree_size])->left = arena_size - 1;
    // Offset of the last node used for allocation.
    (&bins.address[tree_size])->right = arena_size - 1;
}

void initialize_tree()
{
    bins_t bins = get_bins();
    int tree_size = bins.tree_size;
    int i = 0;
    tree_t* root = NULL;
    tree_t* current = NULL;
    while (i < bins.arena_size)
    {
        current = bins.address + i;
        initialize_node(current, i, tree_size);
        root = insert(root, current);
        balancing(root, current);
        root = find_root(current);
        root->color = 0;
        i++;
    }
    while (i < tree_size)
    {
        node_to_null(bins.address + i);
        i++;
    }
    root = find_root(current);
    initialize_last_bin(root);
}

void initialize_node(tree_t* bins, int i, int tree_size)
{
    size_t page_size = get_chunks().page_size;
    bins->offset = page_size * (i + 1);
    bins->parent = tree_size;  // Sets to non-sensical offset.
    bins->left = tree_size;
    bins->right = tree_size;
    bins->size = (uint16_t)page_size;
    bins->busy = 0;
    bins->tree = 1;
    bins->color = 1;
}
