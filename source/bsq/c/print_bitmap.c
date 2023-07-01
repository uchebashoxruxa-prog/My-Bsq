#include "print_bitmap.h"

void print_bit_row_cases(struct bit_matrix* map, struct dimensions coordinates,
                         struct largest_square pack, char* row)
{
    if (coordinates.columns > pack.x - pack.side &&
        coordinates.columns <= pack.x &&
        coordinates.rows > pack.y - pack.side &&
        coordinates.rows <= pack.y)
    {
        row[coordinates.columns] = 'x';
    }
    else if (map->vtable->get_bit(map, coordinates.columns, coordinates.rows))
    {
        row[coordinates.columns] = '.';
    }
    else
    {
        row[coordinates.columns] = 'o';
    }
}

void print_bit_row(struct bit_matrix* map, uint16_t y, struct largest_square pack)
{
    uint16_t x = 0;
    char* row = malloc(map->dimensions.columns + 1);
    while (x < map->dimensions.columns)
    {
        struct dimensions coordinates = {y, x, &dimensions_product};
        print_bit_row_cases(map, coordinates, pack, row);
        x++;
    }
    row[map->dimensions.columns] = '\n';
    write(1, row, map->dimensions.columns + 1);
    free(row);
}

void print_bit_map(struct bit_matrix* map, struct largest_square pack)
{
    my_printf("%d\n", map->dimensions.rows);
    uint16_t y = 0;
    while (y < map->dimensions.rows)
    {
        print_bit_row(map, y, pack);
        //my_printf("\n");
        y++;
    }
}
