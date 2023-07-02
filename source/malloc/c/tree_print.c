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

#include "tree_print.h"

void sort_by_offset(tree_t** array, int size)
{
    for (int i = 0; i < size; ++i)
    {
        for (int j = 0; j < size - i; ++j)
        {
            if (array[j]->offset > array[j + 1]->offset)
            {
                tree_t* swap = array[j + 1];
                array[j + 1] = array[j];
                array[j] = swap;
            }
        }
    }
}

int tree_height(tree_t* root)
{
    int height = 0;
    bins_t bins = get_bins();
    if (root && root != bins.address + bins.tree_size)
    {
        int left_height = tree_height(to_p(root->left));
        int right_height = tree_height(to_p(root->right));
        if (left_height >= right_height)
        {
            height = left_height + 1;
        }
        else
        {
            height = right_height + 1;
        }
    }
    return height;
}

void print_node(tree_t* node)
{
    bins_t bins = get_bins();
    int parent = (node->parent == bins.tree_size) ? 0 : node->parent + 1;
    int left = (node->left == bins.tree_size) ? 0 : node->left + 1;
    int right = (node->right == bins.tree_size) ? 0 : node->right + 1;
    int color = node->color + 1;
    int offset = node->offset - (uint16_t)get_chunks().page_size;
    int size = node->size;
    int busy = node->busy;
    int tree = node->tree;
    printf("p - %d, l - %d, r - %d, c - %d, o - %d, s - %d, b - %d, t - %d\n",
           parent, left, right, color, offset, size, busy, tree);
}

void print_tree(int size)
{
    bins_t bins = get_bins();
    tree_t* node = bins.address;
    if (size == 0 || size > bins.tree_size)
    {
        size = (node + bins.tree_size)->size;
    }
    tree_t* array[bins.tree_size];
    int i = 0;
    while (i < size)
    {
        array[i] = node + i;
        i++;
    }
    //sort_by_offset(array, size - 1);
    i = 0;
    size_t overall = 0;
    while (i < size)
    {
        node = array[i];
        printf("%d.", i + 1);
        print_node(node);
        overall += node->size;
        i++;
    }
    printf("unused space - %ld bytes\n", bins.arena_size *
           get_chunks().page_size - overall);
}

void print_height()
{
    bins_t bins = get_bins();
    tree_t* record = bins.address + bins.tree_size;
    int growth = record->size;
    tree_t* root = to_p(record->offset);
    int logarithm = 2 * log2(growth + 1);
    int height = tree_height(root);
    printf("height - %d, growth - %d, logarithm - %d, log-hei - %d\n", height,
           growth, logarithm, logarithm - height);
}
