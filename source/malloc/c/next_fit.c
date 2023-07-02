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

#include "next_fit.h"

// Goes from last allocation to the last node and probably from the
// beginning to the last allocation.
tree_t* fit_sweep(struct sweeping_pack package, uint16_t size)
{
    tree_t* sweep = package.last_allocation;
    tree_t* last_node = package.last_node;
    tree_t* fit = NULL;
    while (sweep <= last_node && !fit)
    {
        if (sweep->tree && !sweep->busy && sweep->size >= size)
        {
            fit = sweep;
            break;
        }
        sweep++;
    }
    if (!fit)
    {
        last_node = package.last_allocation;
        sweep = get_bins().address;
        while (sweep <= last_node && !fit)
        {
            if (sweep->tree && !sweep->busy && sweep->size >= size)
            {
                fit = sweep;
                break;
            }
            sweep++;
        }
    }
    return fit;
}

// Goes from last allocation to the last node and probably from the
// beginning to the last allocation.
tree_t* new_node_sweep(struct sweeping_pack package)
{
    tree_t* sweep = package.last_allocation;
    tree_t* last_node = package.last_node;
    tree_t* new_node = NULL;
    while (sweep < last_node && !new_node)
    {
        if (!sweep->tree)
        {
            new_node = sweep;
            break;
        }
        sweep++;
    }
    if (!new_node)
    {
        last_node = package.last_allocation;
        sweep = get_bins().address;
        while (sweep < last_node && !new_node)
        {
            if (!sweep->tree)
            {
                new_node = sweep;
                break;
            }
            sweep++;
        }
    }
    return new_node;
}

// If no empty slot is found assigns the next one in the array.
struct return_pack find_fits(uint16_t size)
{
    tree_t* record = get_record();
    tree_t* last_node = to_p(record->left);
    tree_t* last_allocation = to_p(record->right);
    struct sweeping_pack package = {last_node, last_allocation};
    tree_t* fit = fit_sweep(package, size);
    tree_t* new_node = fit;
    if (fit && fit->size > size)
    {
        new_node = new_node_sweep(package);
        if (!new_node && last_node + 1 != record)
        {
            new_node = last_node + 1;
        }
    }
    struct return_pack return_package = {fit, new_node};
    return return_package;
}

// Initializes, inserts and balances the new node.
void split_fit(struct return_pack package, uint16_t size)
{
    tree_t* new_node = package.new_node;
    tree_t* fit = package.fit;
    bins_t bins = get_bins();
    new_node->tree = 1;
    new_node->busy = 1;
    new_node->color = 1;
    new_node->parent = bins.tree_size;
    new_node->left = bins.tree_size;
    new_node->right = bins.tree_size;
    new_node->offset = fit->offset + fit->size - size;
    new_node->size = size;
    fit->size -= size;
    // Insert node to the tree.
    tree_t* root = to_p((bins.address + bins.tree_size)->offset);
    root = find_root(fit);
    insert(root, new_node);
    balancing(root, new_node);
    root->color = 0;
    set_root(find_root(root));
}
