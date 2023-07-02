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

#include "my_free.h"

void call_munmap(void* pointer, size_t size)
{
    int check = munmap(pointer, size);
    if (check)
    {
        perror("munmap failed: ");
    }
}

// Iterates over hash table looking for the relevant record, in case
// there was a collision.
size_t get_chunk_size(void* pointer)
{
    hash_t* chunks = get_chunks().address;
    if (chunks == NULL) return 0;
    size_t hash_size = get_chunks().hash_size;
    unsigned int index = (long)pointer % hash_size;
    while (index < hash_size + 1)
    {
        if ((void*)(&chunks[index])->key == pointer) break;
        index++;
    }
    if (index == hash_size) return 0;  // No record found.
    size_t size = (&chunks[index])->value;
    (&chunks[index])->key = (size_t)-1;  // Deletes the record.
    return size;
}

// Coalesces to the right.
char coalesce_right(void* pointer, bins_t bins, tree_t* node)
{
    char coalesced = 0;
    size_t page_size = get_chunks().page_size;
    int tree_size = bins.tree_size;
    tree_t* root = to_p((bins.address + tree_size)->offset);
    ptrdiff_t difference = page_size * bins.arena_size;
    tree_t* right_neighbor = NULL;
    find_right_neighbor(bins, root, pointer, &difference, &right_neighbor);
    if (right_neighbor && right_neighbor->busy == 0 &&
        (size_t)(right_neighbor->size + node->size) <= page_size)
    {
        right_neighbor->size += node->size;
        delete_node(node);
        coalesced = 1;
    }
    return coalesced;
}

// Coalesces to the left.
char coalesce(void* pointer, bins_t bins, tree_t* node)
{
    char coalesced = 0;
    size_t page_size = get_chunks().page_size;
    int tree_size = bins.tree_size;
    tree_t* root = to_p((bins.address + tree_size)->offset);
    ptrdiff_t difference = page_size * bins.arena_size;
    tree_t* left_neighbor = NULL;
    find_left_neighbor(bins, root, pointer, &difference, &left_neighbor);
    if (left_neighbor && left_neighbor->busy == 0 &&
        (size_t)(left_neighbor->size + node->size) <= page_size)
    {
        left_neighbor->size += node->size;
        delete_node(node);
        coalesced = 1;
    }
    else
    {
        coalesced = coalesce_right(pointer, bins, node);
    }
    return coalesced;
}

size_t get_bin_size(void* pointer)
{
    bins_t bins = get_bins();
    int tree_size = bins.tree_size;
    tree_t* root = to_p((bins.address + tree_size)->offset);
    tree_t* node = find_node(bins, root, pointer);
    size_t size = node->size;
    return size;
}

// Frees the bins if found, coalesces looking at how many left.
int free_bin(void* pointer)
{
    bins_t bins = get_bins();
    if (!bins.address) return 0;
    int tree_size = bins.tree_size;
    tree_t* root = to_p((bins.address + tree_size)->offset);
    tree_t* node = find_node(bins, root, pointer);
    if (node == NULL) return 0;
    if (node->busy == 0)
    {
        perror("double free");
    }
    else
    {
        char coalesced = 0;
        if ((bins.address + tree_size)->size > bins.arena_size)
        {
            coalesced = coalesce(pointer, bins, node);
        }
        if (!coalesced) node->busy = 0;
    }
    return 1;
}

// Frees either a chunk or a bin depending on where the pointer points.
void my_free(void* pointer)
{
    if (pointer == NULL) return;
    int is_bin = free_bin(pointer);
    if (is_bin == 0)
    {
        int size = get_chunk_size(pointer);
        if (size) call_munmap(pointer, size);
    }
}
