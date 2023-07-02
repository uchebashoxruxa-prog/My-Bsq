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

#include "tree_delete_balancing.h"

void fix_r_r_no_red_uncle(tree_t* node, tree_t* parent, tree_t* granny)
{
    if (is_left(parent))
    {
        if (is_left(node))
        {
            swap_colors(parent, granny);
        }
        else
        {
            left_rotate(parent);
            swap_colors(node, granny);
        }
        right_rotate(granny);
    }
    else
    {
        if (is_left(node))
        {
            right_rotate(parent);
            swap_colors(node, granny);
        }
        else
        {
            swap_colors(parent, granny);
        }
        left_rotate(granny);
    }
}

void fix_red_red(tree_t* node)
{
    if (is_root(node))
    {
        node->color = BLACK;
        return;
    }
    tree_t* parent = find_parent(node);
    tree_t* granny = find_parent(parent);
    tree_t* uncle = find_uncle(node);
    if (parent->color != BLACK)
    {
        if (uncle && uncle->color == RED)
        {
            parent->color = BLACK;
            uncle->color = BLACK;
            granny->color = RED;
            fix_red_red(granny);
        }
        else
        {
            fix_r_r_no_red_uncle(node, parent, granny);
        }
    }
}

void fix_d_b_red_nephew(tree_t* sibling, tree_t* parent, bins_t bins)
{
    if (sibling->left != bins.tree_size && to_p(sibling->left)->color == RED)
    {
        if (is_left(sibling))
        {
            to_p(sibling->left)->color = sibling->color;
            sibling->color = parent->color;
            right_rotate(parent);
        }
        else
        {
            to_p(sibling->left)->color = parent->color;
            right_rotate(sibling);
            left_rotate(parent);
        }
    }
    else
    {
        if (is_left(sibling))
        {
            to_p(sibling->right)->color = parent->color;
            left_rotate(sibling);
            right_rotate(parent);
        }
        else
        {
            to_p(sibling->right)->color = sibling->color;
            sibling->color = parent->color;
            left_rotate(parent);
        }
    }
    parent->color = BLACK;
}

void fix_d_b_red_bro(tree_t* node, tree_t* sibling, tree_t* parent)
{
    parent->color = RED;
    sibling->color = BLACK;
    if (is_left(sibling))
    {
        right_rotate(parent);
    }
    else
    {
        left_rotate(parent);
    }
    fix_double_black(node);
}

void fix_double_black(tree_t* node)
{
    if (is_root(node)) return;
    bins_t bins = get_bins();
    tree_t* sibling = find_sibling(node);
    tree_t* parent = find_parent(node);
    if (!sibling && parent)
    {
        fix_double_black(parent);
    }
    else if (sibling && parent)
    {
        if (sibling->color == RED)
        {
            fix_d_b_red_bro(node, sibling, parent);
        }
        else
        {
            if (has_red_child(sibling))
            {
                fix_d_b_red_nephew(sibling, parent, bins);
            }
            else
            {
                sibling->color = RED;
                if (parent->color == BLACK)
                {
                    fix_double_black(parent);
                }
                else
                {
                    parent->color = BLACK;
                }
            }
        }
    }
}
