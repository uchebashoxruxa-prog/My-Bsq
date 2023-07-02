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

#include "my_realloc.h"

void* realloc_copy(void* pointer, size_t size)
{
    char* new_pointer = my_malloc(size);
    size_t copy_size = get_bin_size(pointer);
    if (!copy_size) copy_size = get_chunk_size(pointer);
    if (copy_size > size) copy_size = size;
    for (size_t i = 0; i < copy_size; i++)
    {
        new_pointer[i] = ((char*)pointer)[i];
    }
    return (void*)new_pointer;
}

// my_realloc will always allocate a new memory slot, unlike glibc realloc.
void* my_realloc(void* pointer, size_t size)
{
    void* new_pointer = NULL;
    if (pointer == NULL)
    {
        new_pointer = my_malloc(size);
    }
    else if (size == 0)
    {
        my_free(pointer);
    }
    else
    {
        new_pointer = realloc_copy(pointer, size);
        if (pointer != new_pointer) my_free(pointer);
    }
    return new_pointer;
}
