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

#include "tree_insert_balancing.h"

tree_t* case_a_2(tree_t* node, tree_t* parent, tree_t* granny)
{
    if (node == to_p(parent->right))
    {
        rotate_left(parent);
    }
    else
    {
        rotate_right(granny);
        swap_colors(parent, granny);
    }
    return parent;
}

tree_t* case_b_2(tree_t* node, tree_t* parent, tree_t* granny)
{
    if (node == to_p(parent->left))
    {
        rotate_right(parent);
    }
    else
    {
        rotate_left(granny);
        swap_colors(parent, granny);
    }
    return parent;
}

tree_t* case_a(tree_t* node, tree_t* parent, tree_t* granny)
{
    tree_t* uncle = to_p(granny->right);
    tree_t* tree_null = to_p(get_bins().tree_size);
    if (uncle != NULL && uncle != tree_null && uncle->color == 1)  // Case 1.
    {
        granny->color = 1;
        parent->color = 0;
        uncle->color = 0;
        node = granny;
    }
    else  // Case 2.
    {
        node = case_a_2(node, parent, granny);
    }
    return node;
}

tree_t* case_b(tree_t* node, tree_t* parent, tree_t* granny)
{
    tree_t* uncle = to_p(granny->left);
    tree_t* tree_null = to_p(get_bins().tree_size);
    if (uncle != NULL && uncle != tree_null && uncle->color == 1)  // Case 1.
    {
        granny->color = 1;
        parent->color = 0;
        uncle->color = 0;
        node = granny;
    }
    else  // Case 2.
    {
        node = case_b_2(node, parent, granny);
    }
    return node;
}

void balancing(tree_t* root, tree_t* node)
{
    tree_t* parent = NULL;
    tree_t* granny = NULL;
    while (node != root && node->color != 0 && to_p(node->parent)->color == 1)
    {
        parent = find_parent(node);
        granny = (parent) ? find_parent(parent) : NULL;
        if (parent && granny)
        {
            if (parent == to_p(granny->left))  // Case A.
            {
                node = case_a(node, parent, granny);
            }
            else if (parent == to_p(granny->right))  // Case B.
            {
                node = case_b(node, parent, granny);
            }
        }
        else
        {
            break;
        }
    }
}
