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

#include "tree_delete.h"

void node_to_null(tree_t* node)
{
    bins_t bins = get_bins();
    node->tree = 0;
    node->busy = 0;
    node->parent = bins.tree_size;
    node->left = bins.tree_size;
    node->right = bins.tree_size;
    node->offset = 0;
    node->size = 0;
    node->color = 0;
}

void delete_node_case_a(tree_t* node, bins_t bins, tree_t* parent,
                        bool both_black)
{
    if (is_root(node))
    {
        (bins.address + bins.tree_size)->offset = bins.tree_size;
    }
    else
    {
        if (both_black)
        {
            fix_double_black(node);
        }
        else
        {
            tree_t* sibling = find_sibling(node);
            if (sibling) sibling->color = RED;
        }
        if (is_left(node))
        {
            parent->left = bins.tree_size;
        }
        else
        {
            parent->right = bins.tree_size;
        }
    }
    node_to_null(node);
    (bins.address + bins.tree_size)->size -= 1;
}

void delete_node_case_b(tree_t* node, bins_t bins, tree_t* child,
                        tree_t* parent, bool both_black)
{
    if (is_root(node))
    {
        swap_values(node, child);
        node->left = bins.tree_size;
        node->right = bins.tree_size;
        node_to_null(child);
        (bins.address + bins.tree_size)->size -= 1;
    }
    else
    {
        if (is_left(node))
        {
            parent->left = to_i(child);
        }
        else
        {
            parent->right = to_i(child);
        }
        node_to_null(node);
        (bins.address + bins.tree_size)->size -= 1;
        child->parent = to_i(parent);
        if (both_black)
        {
            fix_double_black(child);
        }
        else
        {
            child->color = BLACK;
        }
    }
}

void delete_node(tree_t* node)
{
    bins_t bins = get_bins();
    tree_t* child = replace(node);
    bool both_black = (!child || child->color == BLACK) && node->color == BLACK;
    tree_t* parent = find_parent(node);
    if (!parent) return;
    // Case A.
    if (child == NULL)
    {
        delete_node_case_a(node, bins, parent, both_black);
        return;
    }
    // Case B.
    if (node->left == bins.tree_size || node->right == bins.tree_size)
    {
        delete_node_case_b(node, bins, child, parent, both_black);
        return;
    }
    swap_values(node, child);
    delete_node(child);
}
