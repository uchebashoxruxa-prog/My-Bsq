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

#include "tree_rotate.h"

// Rotations for insert.
void rotate_right(tree_t* node)
{
    tree_t* left = to_p(node->left);
    node->left = left->right;
    int tree_size = get_bins().tree_size;
    if (node->left != tree_size) to_p(node->left)->parent = to_i(node);
    left->parent = node->parent;
    if (node->parent == tree_size)
    {
        (get_bins().address + tree_size)->offset = to_i(left);
    }
    else if (to_i(node) == to_p(node->parent)->left)
    {
        to_p(node->parent)->left = to_i(left);
    }
    else if (to_i(node) == to_p(node->parent)->right)
    {
        to_p(node->parent)->right = to_i(left);
    }
    left->right = to_i(node);
    node->parent = to_i(left);
}

void rotate_left(tree_t* node)
{
    tree_t* right = to_p(node->right);
    node->right = right->left;
    int tree_size = get_bins().tree_size;
    if (node->right != tree_size) to_p(node->right)->parent = to_i(node);
    right->parent = node->parent;
    if (node->parent == tree_size)
    {
        (get_bins().address + tree_size)->offset = to_i(right);
    }
    else if (to_i(node) == to_p(node->parent)->left)
    {
        to_p(node->parent)->left = to_i(right);
    }
    else if (to_i(node) == to_p(node->parent)->right)
    {
        to_p(node->parent)->right = to_i(right);
    }
    right->left = to_i(node);
    node->parent = to_i(right);
}

// Rotations for delete.
void left_rotate(tree_t* node)
{
    bins_t bins = get_bins();
    if (is_root(node))
    {
        (bins.address + bins.tree_size)->offset = node->right;
    }
    tree_t* new_parent = to_p(node->right);
    move_down(node, new_parent);
    node->right = new_parent->left;
    if (new_parent->left != bins.tree_size)
    {
        to_p(new_parent->left)->parent = to_i(node);
    }
    new_parent->left = to_i(node);
}

void right_rotate(tree_t* node)
{
    bins_t bins = get_bins();
    if (is_root(node))
    {
        (bins.address + bins.tree_size)->offset = node->left;
    }
    tree_t* new_parent = to_p(node->left);
    move_down(node, new_parent);
    node->left = new_parent->right;
    if (new_parent->right != bins.tree_size)
    {
        to_p(new_parent->right)->parent = to_i(node);
    }
    new_parent->right = to_i(node);
}

void swap_colors(tree_t* node_1, tree_t* node_2)
{
    uint16_t swap = node_1->color;
    node_1->color = node_2->color;
    node_2->color = swap;
}

void swap_values(tree_t* node_1, tree_t* node_2)
{
    uint16_t swap = node_1->offset;
    node_1->offset = node_2->offset;
    node_2->offset = swap;
    swap = node_1->size;
    node_1->size = node_2->size;
    node_2->size = swap;
    swap = node_1->busy;
    node_1->busy = node_2->busy;
    node_2->busy = swap;
}
