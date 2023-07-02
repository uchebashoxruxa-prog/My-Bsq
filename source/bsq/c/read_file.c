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

#include "read_file.h"

// Keeps track of the read amount in a variable of the caller, performs
// the initial and routine writes to the structure.
struct bit_matrix* buffering(struct bit_matrix* map, struct string buffer,
                             uint32_t* read_amount)
{
    int32_t read_size = buffer.size;
    if (!*read_amount)
    {
        struct dimensions dimensions = get_dimensions(buffer);
        map = bit_matrix_initialize(map, dimensions);
        int i = 0;
        while (buffer.string[i] != '\n') i++;
        read_size -= i + 1;
    }
    if (map && map->dimensions.base.rows > 0 && map->row)
    {
        map->fill(map, buffer, *read_amount);
    }
    *read_amount += read_size;
    return map;
}

// Defines the page size, allocates the reading buffer, reads the file until
// the end, saving it to the bit_matrix structure.
struct bit_matrix* read_file(int file_descriptor)
{
    struct bit_matrix* map = NULL;
    unsigned page_size = 4096;
    unsigned buffer_size = 15 * page_size;
    char* buffer_string = my_malloc(buffer_size);
    int32_t read_size = 0;
    uint32_t read_amount = 0;
    while ((read_size = read(file_descriptor, buffer_string, buffer_size)) > 0)
    {
        struct string buffer = {buffer_string, read_size};
        map = buffering(map, buffer, &read_amount);
    }
    my_free(buffer_string);
    if (read_size == -1)
    {
        my_perror("Cannot read file");
    }
    return map;
}
