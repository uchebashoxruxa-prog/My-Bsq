#include "bit_map.h"

uint16_t fill_bit_row(struct bit_matrix* map, struct string buffer, uint16_t y, uint16_t i)
{
    uint16_t x = 0;
    while (x < map->dimensions.columns)
    {
        if (buffer.string[x + i] == '.')
        {
            map->vtable->set_bit(map, y, x, true);
        }
        else if (buffer.string[x + i] == 'o')
        {
            map->vtable->set_bit(map, y, x, false);
        }
        x++;
    }
    return x;
}

void fill_bit_map(struct bit_matrix* map, struct string buffer)
{
    uint16_t i = 0;
    while (buffer.string[i - 1] != '\n') i++;
    uint16_t y = 0;
    while (i < buffer.size)
    {
        uint16_t x = fill_bit_row(map, buffer, y, i);
        i += x + 1;
        y++;
    }
}

void print_bit_row(struct bit_matrix* map, uint16_t y)
{
    uint16_t x = 0;
    while (x < map->dimensions.columns)
    {
        if (map->vtable->get_bit(map, y, x))
        {
            my_printf(".");
        }
        else
        {
            my_printf("o");
        }
        x++;
    }
}


void print_bit_map(struct bit_matrix* map)
{
    my_printf("%d\n", map->dimensions.rows);
    uint16_t y = 0;
    while (y < map->dimensions.rows)
    {
        print_bit_row(map, y);
        my_printf("\n");
        y++;
    }
}

