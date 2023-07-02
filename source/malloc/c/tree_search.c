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

#include "tree_search.h"

// Recursively searches the tree for a node.
tree_t* find_node(bins_t bins, tree_t* root, void* pointer)
{
    tree_t* node = NULL;
    int tree_size = bins.tree_size;
    void* bin_location = (void*)((size_t)bins.address + root->offset);
    if (bin_location == pointer)
    {
        node = root;
    }
    else if (bin_location > pointer && root->left != tree_size)
    {
        node = find_node(bins, to_p(root->left), pointer);
    }
    else if (bin_location < pointer && root->right != tree_size)
    {
        node = find_node(bins, to_p(root->right), pointer);
    }
    return node;
}

// Updetes its own state in two variables of the callee.
void find_left_neighbor(bins_t bins, tree_t* root, void* pointer,
                        ptrdiff_t* difference, tree_t** left_neighbor)
{
    int tree_size = bins.tree_size;
    void* bin_location = (void*)((size_t)bins.address + root->offset);
    ptrdiff_t diff_now = pointer - bin_location;
    if (diff_now > 0 && *difference > diff_now)
    {
        *difference = diff_now;
        *left_neighbor = root;
    }
    if (bin_location > pointer && root->left != tree_size)
    {
        find_left_neighbor(bins, to_p(root->left), pointer, difference,
                           left_neighbor);
    }
    else if (bin_location < pointer && root->right != tree_size)
    {
        find_left_neighbor(bins, to_p(root->right), pointer, difference,
                           left_neighbor);
    }
}

// Updetes its own state in two variables of the callee.
void find_right_neighbor(bins_t bins, tree_t* root, void* pointer,
                         ptrdiff_t* difference, tree_t** right_neighbor)
{
    int tree_size = bins.tree_size;
    void* bin_location = (void*)((size_t)bins.address + root->offset);
    ptrdiff_t diff_now = bin_location - pointer;
    if (diff_now > 0 && *difference > diff_now)
    {
        *difference = diff_now;
        *right_neighbor = root;
    }
    if (bin_location > pointer && root->left != tree_size)
    {
        find_right_neighbor(bins, to_p(root->left), pointer, difference,
                            right_neighbor);
    }
    else if (bin_location < pointer && root->right != tree_size)
    {
        find_right_neighbor(bins, to_p(root->right), pointer, difference,
                            right_neighbor);
    }
}
