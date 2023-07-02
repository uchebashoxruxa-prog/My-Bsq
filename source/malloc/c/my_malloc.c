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

#include "my_malloc.h"

void* malloc_chunk(size_t size)
{
    hash_t* chunks = get_chunks().address;
    if (chunks == NULL)
    {
        set_chunks_address(create_chunks());
    }
    void* pointer = NULL;
    if (check_hash_load())
    {
        pointer = call_mmap(size);
        save_chunk_size(pointer, size);
    }
    return pointer;
}

void* malloc_bin(size_t size)
{
    tree_t* bins = get_bins().address;
    if (bins == NULL)
    {
        bins = create_bins();
        set_bins_address(bins);
        initialize_tree();
    }
    void* pointer = NULL;
    if (check_tree_size())
    {
        pointer = add_node((uint16_t)size);
    }
    return pointer;
}

// Allocates either a chunk or a bin looking at the requested size.
void* my_malloc(size_t size)
{
    if (size == 0) return NULL;
    void* pointer = NULL;
    size_t page_size = get_chunks().page_size;
    if (size >= page_size)
    {
        pointer = malloc_chunk(size);
    }
    else
    {
        pointer = malloc_bin(size);
    }
    return pointer;
}
