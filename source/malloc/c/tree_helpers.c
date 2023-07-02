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

#include "tree_helpers.h"

char is_left(tree_t* node)
{
    if (to_p(node->parent)->left == to_i(node)) return 1;
    return 0;
}

tree_t* find_parent(tree_t* child)
{
    bins_t bins = get_bins();
    if (child && child->parent != bins.tree_size) return to_p(child->parent);
    return NULL;
}

tree_t* get_record()
{
    bins_t bins = get_bins();
    tree_t* record = bins.address + bins.tree_size;
    return record;
}

tree_t* find_uncle(tree_t* nephew)
{
    tree_t* uncle = NULL;
    tree_t* parent = find_parent(nephew);
    tree_t* granny = find_parent(parent);
    if (parent && granny)
    {
        if (is_left(parent))
        {
            uncle = to_p(granny->right);
        }
        else
        {
            uncle = to_p(granny->left);
        }
    }
    if (uncle == get_record()) uncle = NULL;
    return uncle;
}

tree_t* find_sibling(tree_t* node)
{
    if (!node) return NULL;
    bins_t bins = get_bins();
    if (node && node->parent == bins.tree_size) return NULL;
    tree_t* parent = to_p(node->parent);
    tree_t* sibling = NULL;
    if (is_left(node))
    {
        sibling = to_p(parent->right);
    }
    else
    {
        sibling = to_p(parent->left);
    }
    if (sibling == get_record()) sibling = NULL;
    return sibling;
}

void move_down(tree_t* node, tree_t* new_parent)
{
    tree_t* parent = find_parent(node);
    if (parent)
    {
        if (is_left(node))
        {
            parent->left = to_i(new_parent);
        }
        else
        {
            parent->right = to_i(new_parent);
        }
        new_parent->parent = to_i(parent);
    }
    else
    {
        new_parent->parent = get_bins().tree_size;
    }
    if (new_parent)
    {
        node->parent = to_i(new_parent);
    }
    else
    {
        node->parent = get_bins().tree_size;
    }
}

bool has_red_child(tree_t* node)
{
    bins_t bins = get_bins();
    bool left = node->left != bins.tree_size && to_p(node->left)->color == 1;
    bool right = node->right != bins.tree_size && to_p(node->right)->color == 1;
    return left || right;
}

void set_root(tree_t* node)
{
    bins_t bins = get_bins();
    uint16_t null = bins.tree_size;
    (bins.address + null)->offset = to_i(node);
}

tree_t* find_root(tree_t* node)
{
    if (node->tree == 0)
    {
        perror("can't find root");
        return NULL;
    }
    bins_t bins = get_bins();
    uint16_t null = bins.tree_size;
    while (node->parent != null)
    {
        node = to_p(node->parent);
    }
    //(bins.address + null)->offset = to_i(node);
    return node;
}

char is_root(tree_t* node)
{
    bins_t bins = get_bins();
    tree_t* root = to_p((bins.address + bins.tree_size)->offset);
    if (node == root) return 1;
    return 0;
}

tree_t* successor(tree_t* node)
{
    bins_t bins = get_bins();
    tree_t* successor = node;
    while (successor->left != bins.tree_size)
    {
        successor = to_p(successor->left);
    }
    return successor;
}

tree_t* replace(tree_t* node)
{
    tree_t* replacement = NULL;
    bins_t bins = get_bins();
    if (node->left != bins.tree_size && node->right != bins.tree_size)
    {
        replacement = successor(to_p(node->right));
    }
    else if (node->left == bins.tree_size && node->right == bins.tree_size)
    {
        replacement = NULL;
    }
    else if (node->left != bins.tree_size)
    {
        replacement = to_p(node->left);
    }
    else if (node->right != bins.tree_size)
    {
        replacement = to_p(node->right);
    }
    return replacement;
}
