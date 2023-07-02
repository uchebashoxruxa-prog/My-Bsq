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

#include "chunks.h"

// Initializes the hash table page.
void chunks_to_f(hash_t* chunks)
{
    size_t hash_size = get_chunks().hash_size;
    int number_of_chunks = hash_size + 1;
    for (int i = 0; i < number_of_chunks; i++)
    {
        // Sets key to FF.
        (&chunks[i])->key = (size_t)-1;
    }
}

// Calls mmap for the metadata page.
void* create_chunks()
{
    size_t page_size = get_chunks().page_size;
    void* pointer = mmap(0, page_size, PROT_READ | PROT_WRITE,
                         MAP_ANON | MAP_PRIVATE, -1, 0);
    if (pointer == MAP_FAILED)
    {
        perror("mmap failed: ");
        return NULL;
    }
    hash_t* chunks = (hash_t*)pointer;
    chunks_to_f(chunks);
    size_t hash_size = get_chunks().hash_size;
    (&chunks[hash_size])->value = 0;  // Sets the load count.
    return pointer;
}

// Calls mmap for the allocation.
void* call_mmap(size_t size)
{
    void* pointer =
        mmap(0, size, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
    if (pointer == MAP_FAILED)
    {
        perror("mmap failed: ");
        return NULL;
    }
    return pointer;
}

// Writes to the table.
void save_chunk_size(void* pointer, size_t size)
{
    hash_t* chunks = get_chunks().address;
    size_t hash_size = get_chunks().hash_size;
    // Hash function is a simple modulo division for clarity's sake.
    unsigned int index = (long)pointer % hash_size;
    // Open addressing collision resolution with linear probing.
    while (index < hash_size)
    {
        // Checks whether the bucket is empty.
        if ((&chunks[index])->key == (size_t)-1) break;
        index++;
    }
    (&chunks[index])->key = (size_t)pointer;
    (&chunks[index])->value = size;
    (&chunks[hash_size])->value += 1;
}

// Returns 1 if hash table isn't too loaded.
int check_hash_load()
{
    hash_t* chunks = get_chunks().address;
    int hash_size = get_chunks().hash_size;
    return (&chunks[hash_size])->value < (size_t)hash_size / 2;
}
