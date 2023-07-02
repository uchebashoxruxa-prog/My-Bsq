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

#include "structures.h"

// Transforms integer to pointer.
tree_t* to_p(uint16_t integer)
{
    tree_t* bins = get_bins().address;
    bins += integer;
    return bins;
}

// Transforms pointer to integer.
uint16_t to_i(tree_t* pointer)
{
    if (!pointer) return get_bins().tree_size;
    tree_t* bins = get_bins().address;
    ptrdiff_t difference = pointer - bins;
    return (uint16_t)difference;
}

static chunks_t chunks = {.hash_size = 127,   // In hashtable buckets.
                          .page_size = 4096,  // In bytes.
                          .address = NULL};

void set_chunks_address(void* pointer)
{
    chunks.address = (hash_t*)pointer;
}

chunks_t get_chunks(void)
{
    return chunks;
}

static bins_t bins = {
    .arena_size = 8,  // In pages.
                      // In nodes. Page size roughly divided by sizeof(tree_t).
    .tree_size = 511,
    .address = NULL};

bins_t get_bins()
{
    return bins;
}

void set_bins_address(void* pointer)
{
    bins.address = (tree_t*)pointer;
}
