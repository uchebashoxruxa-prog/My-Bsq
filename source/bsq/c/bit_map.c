#include "bit_map.h"

uint16_t fill_bit_row(struct bit_matrix* map, struct string buffer, struct dimensions coordinates, uint16_t i)
{
    unsigned j = 0;
    while (i + j < buffer.size && buffer.string[i + j] != '\n')
           //&& coordinates.rows < map->dimensions.columns)
    {
        if (buffer.string[i + j] == '.')
        {
            map->vtable->set_bit(map, coordinates, true);
        }
        else if (buffer.string[i + j] == 'o')
        {
            map->vtable->set_bit(map, coordinates, false);
        }
        else
        {
            my_perror("File is broken");
        }
        coordinates.columns++;
        j++;
    }
    return j;
}

void fill_loop(struct bit_matrix* map, struct string buffer, struct dimensions coordinates, uint16_t i)
{
    while (i < buffer.size)
    {
        if (buffer.string[i] == '\n')
        {
            i++;
            coordinates.columns = 0;
            coordinates.rows++;
        }
        i += fill_bit_row(map, buffer, coordinates, i) + 1;
        coordinates.rows++;
        coordinates.columns = 0;
    }
}

void fill_bit_map(struct bit_matrix* map, struct string buffer, uint32_t read_amount)
{
    struct dimensions coordinates = {0, 0, &dimensions_product};
    uint16_t i = 0;
    if (read_amount > 0)
    {
        struct div div = my_div(read_amount, map->dimensions.columns + 1);
        coordinates.rows = div.quotient;
        coordinates.columns = div.remainder;
    }
    else
    {
        while (buffer.string[i] != '\n') i++;
        i++;
    }
    fill_loop(map, buffer, coordinates, i);
}

void print_bit_row(struct bit_matrix* map, uint16_t y)
{
    // To do: put row into a buffer and print the buffer.
    uint16_t x = 0;
    while (x < map->dimensions.columns)
    {
        if (map->vtable->get_bit(map, x, y))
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

