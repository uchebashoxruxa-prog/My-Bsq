#include "print_bitmap.h"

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

void print_bit_row(struct bit_matrix* map, uint16_t y,
                   struct largest_square pack)
{
    uint16_t x = 0;
    char* row = malloc(map->dimensions.base.columns + 1);
    while (x < map->dimensions.base.columns)
    {
        struct dimensions_base base = {y, x};
        struct dimensions coordinates = {base, &dimensions_product};
        print_bit_row_cases(map, coordinates, pack, row);
        x++;
    }
    row[map->dimensions.base.columns] = '\n';
    write(1, row, map->dimensions.base.columns + 1);
    free(row);
}

void print_bit_map(struct bit_matrix* map, struct largest_square pack)
{
    uint16_t y = 0;
    while (y < map->dimensions.base.rows)
    {
        print_bit_row(map, y, pack);
        y++;
    }
}
