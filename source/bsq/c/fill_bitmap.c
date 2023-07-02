#include "fill_bitmap.h"

// Checks the current line and writes it to the bit_matrix structure.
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
        coordinates.base.columns++;
        j++;
    }
    return j;
}

// Iterates over the map's columns. Calls helper for the rows.
void fill_loop(struct bit_matrix* map, struct string buffer,
               struct dimensions coordinates, uint16_t i)
{
    while (i < buffer.size)
    {
        if (buffer.string[i] == '\n')
        {
            i++;
            coordinates.base.columns = 0;
            coordinates.base.rows++;
        }
        i += fill_bit_row(map, buffer, coordinates, i) + 1;
        coordinates.base.rows++;
        coordinates.base.columns = 0;
    }
}

// Converts the mark on the one-dimensional map representation to two-dimensional
// coordinates and passes them to the helper.
void fill_bit_map(struct bit_matrix* map, struct string buffer,
                  uint32_t read_amount)
{
    struct dimensions_base base = {0, 0};
    struct dimensions coordinates = {base, &dimensions_product};
    uint16_t i = 0;
    if (read_amount > 0)
    {
        struct div div = my_div(read_amount, map->dimensions.base.columns + 1);
        coordinates.base.rows = div.quotient;
        coordinates.base.columns = div.remainder;
    }
    else
    {
        while (buffer.string[i] != '\n') i++;
        i++;
    }
    fill_loop(map, buffer, coordinates, i);
}
