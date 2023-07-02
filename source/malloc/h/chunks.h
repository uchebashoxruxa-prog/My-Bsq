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

#ifndef MY_BSQ_SOURCE_MALLOC_H_CHUNKS_H
#define MY_BSQ_SOURCE_MALLOC_H_CHUNKS_H

#include <sys/mman.h>
#include <stdio.h>

#include "structures.h"

// Sets the hash table to FF.
void chunks_to_f(hash_t* chunks);

// Creates a page to hold the hash table.
void* create_chunks();

// Creates generic multi-page chunks.
void* call_mmap(size_t size);

// Saves the size to hash table for future free() call.
void save_chunk_size(void* pointer, size_t size);

// Checks whether hash table isn't too loaded.
int check_hash_load();

#endif  // MY_BSQ_SOURCE_MALLOC_H_CHUNKS_H
