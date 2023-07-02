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

#include "get_dimensions.h"

// Iteratively checks the first line of the file and returns it as string.
bool rows_to_string(struct string rows, struct string buffer)
{
    bool file_broken = false;
    uint16_t i = 0;
    while (buffer.string[i] != '\n' && !file_broken && i <= buffer.size)
    {
        if (buffer.string[i] >= '0' && buffer.string[i] <= '9' &&
            i < rows.size - 1)
        {
            rows.string[i] = buffer.string[i];
        }
        else
        {
            file_broken = true;
        }
        i++;
    }
    rows.string[i] = '\0';
    return file_broken;
}

// Puts the first line in a string and sends it to the helper.
struct dimensions get_dimensions(struct string buffer)
{
    struct dimensions_base base = {0, 0};
    struct dimensions dimensions = {base, &dimensions_product};
    int int_length = 6;
    char* rows_number = my_malloc(int_length);
    struct string rows = {rows_number, int_length};
    bool file_broken = rows_to_string(rows, buffer);
    if (!file_broken)
    {
        dimensions = get_columns(rows, buffer);
    }
    else
    {
        my_perror("File's first line broken");
    }
    my_free(rows_number);
    return dimensions;
}
