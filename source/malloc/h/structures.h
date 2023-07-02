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

#ifndef MY_BSQ_SOURCE_MALLOC_H_STRUCTURES_H
#define MY_BSQ_SOURCE_MALLOC_H_STRUCTURES_H

#include <stddef.h>
#include <stdint.h>

// Definitions in the header file because structures are public.

// Hashtable structure for chunks.
// We could have represented size as multiple of pages so it would take
// only one byte, and we could have shaved 3 bits off the key field because
// it is page-aligned. However the assignment emphasizes speed hence
// the space trade-off, at least for the large sizes.
typedef struct hash_s
{
    size_t key;    // For pointer to a multi-page chunk.
    size_t value;  // Size of the allocated chunk.
} hash_t;

// Binary search tree node structure for bins. 8 bytes in size.
// Ordered by offset.
typedef struct tree_s
{
    // Offsets, in tree node structures, from the arena's beginning
    // for the parent and left and right nodes. 4 bytes in size.
    uint32_t parent : 14;
    uint32_t left : 9;
    uint32_t right : 9;
    // Offset, in bytes, from the the beginning of the arena.
    uint16_t offset;
    // Two bytes.
    uint16_t size : 13;  // Size, in bytes, of the allocated bin.
    uint16_t busy : 1;   // Flag for free(). Zero if freed.
    uint16_t tree : 1;   // Flag for the tree array. One if occupied.
    uint16_t color : 1;  // Flag for red-black tree. One if red.
} tree_t;

// Makes pointers out of node offsets.
tree_t* to_p(uint16_t integer);

// Makes node offsets out of pointers.
uint16_t to_i(tree_t* pointer);

// Structures for static variables.

typedef struct chunks_s
{
    size_t hash_size;
    size_t page_size;
    hash_t* address;
} chunks_t;

typedef struct bins_s
{
    char arena_size;
    int tree_size;
    tree_t* address;
} bins_t;

// Setter and getter functions for static structures.

void set_chunks_address(void* pointer);

chunks_t get_chunks(void);

bins_t get_bins();

void set_bins_address(void* pointer);

#endif  // MY_BSQ_SOURCE_MALLOC_H_STRUCTURES_H
