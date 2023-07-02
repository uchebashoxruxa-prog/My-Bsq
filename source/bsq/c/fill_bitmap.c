#include "fill_bitmap.h"

uint16_t fill_bit_row(struct bit_matrix* map, struct string buffer,
                      struct dimensions coordinates, uint16_t i)
{
    unsigned j = 0;
    while (i + j < buffer.size && buffer.string[i + j] != '\n')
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

void fill_loop(struct bit_matrix* map, struct string buffer,
               struct dimensions coordinates, uint16_t i)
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

void fill_bit_map(struct bit_matrix* map, struct string buffer,
                  uint32_t read_amount)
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
