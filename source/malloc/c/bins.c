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

#include "bins.h"

// Calls mmap to allocate memory.
void* create_bins()
{
    size_t page_size = get_chunks().page_size;
    char arena_size = get_bins().arena_size;
    void* pointer = mmap(0, page_size * (arena_size + 1),
                         PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (pointer == MAP_FAILED)
    {
        perror("mmap failed: ");
        return NULL;
    }
    return pointer;
}

// Returns 1 if tree hasn't overgrown.
int check_tree_size()
{
    tree_t* bins = get_bins().address;
    int tree_size = get_bins().tree_size;
    return (&bins[tree_size])->size < (uint16_t)tree_size - 1;
}

// Checks whether the last node is indeed the last.
bool check_last_node(tree_t* node)
{
    bool check = true;
    int place = to_i(node) + 1;
    bins_t bins = get_bins();
    while (place < bins.tree_size)
    {
        if ((bins.address + place)->tree == 1) check = false;
        place++;
    }
    return check;
}

// Searches for the good memory fit and empty slot for the node,
// inserts the node and updates metadata in the last record.
void* add_node(uint16_t size)
{
    void* pointer = NULL;
    struct return_pack package = find_fits(size);
    tree_t* fit = package.fit;
    tree_t* new_node = package.new_node;
    if (!new_node) perror("Can't place node");
    if (!fit)
    {
        perror("Can't allocate");
    }
    else if (fit && new_node && fit != new_node)
    {
        split_fit(package, size);
        bins_t bins = get_bins();
        tree_t* record = bins.address + bins.tree_size;
        record->size += 1;
        if (check_last_node(new_node))
        {
            record->left = to_i(new_node);
        }
        record->right = to_i(fit);
        pointer = (void*)((size_t)bins.address + new_node->offset);
    }
    else if (fit && new_node && fit == new_node)
    {
        fit->busy = 1;
        pointer = (void*)((size_t)(get_bins().address) + fit->offset);
    }
    return pointer;
}
