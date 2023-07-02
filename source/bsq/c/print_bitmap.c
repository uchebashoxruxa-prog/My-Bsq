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

#include "print_bitmap.h"

// Checks whether the current coordinate is within the largest square's range,
// marks it with 'x' if it is or with dots and doughnuts appropriately.
void print_bit_row_cases(struct bit_matrix* map, struct dimensions coordinates,
                         struct largest_square pack, char* row)
{
    if (coordinates.base.columns > pack.base.columns - pack.side &&
        coordinates.base.columns <= pack.base.columns &&
        coordinates.base.rows > pack.base.rows - pack.side &&
        coordinates.base.rows <= pack.base.rows)
    {
        row[coordinates.base.columns] = 'x';
    }
    else if (map->vtable->get_bit(map, coordinates.base.columns,
                                  coordinates.base.rows))
    {
        row[coordinates.base.columns] = '.';
    }
    else
    {
        row[coordinates.base.columns] = 'o';
    }
}

// Dynamically allocates a string for row representation, iterates over
// columns filling it with other function's help and writes the resulting string
// to the standard output.
void print_bit_row(struct bit_matrix* map, uint16_t y,
                   struct largest_square pack, char* row)
{
    uint16_t x = 0;
    while (x < map->dimensions.base.columns)
    {
        struct dimensions_base base = {y, x};
        struct dimensions coordinates = {base, &dimensions_product};
        print_bit_row_cases(map, coordinates, pack, row);
        x++;
    }
    row[map->dimensions.base.columns] = '\n';
    write(1, row, map->dimensions.base.columns + 1);
}


// Iterates over rows.
void print_bit_map(struct bit_matrix* map, struct largest_square pack)
{
    uint16_t y = 0;
    char* row = my_malloc(map->dimensions.base.columns + 1);
    while (y < map->dimensions.base.rows)
    {
        print_bit_row(map, y, pack, row);
        y++;
    }
    my_free(row);
}
