#include "bit_matrix.h"

void bit_matrix_set_bit(struct bit_matrix* map, struct dimensions coordinates, bool value)
{
    uint32_t index = map->dimensions.columns * coordinates.rows
                     + coordinates.columns;
    struct div div = my_div(index, 8);
    //my_printf("index - %d\n", index);
    //print_dimensions(map->dimensions);
    //print_dimensions(coordinates);
    //print_div(div);
    if (value)
    {
        map->row[div.quotient] |= 1 << div.remainder;
    }
    else
    {
        map->row[div.quotient] &= ~(1 << div.remainder);
    }
}

uint8_t bit_matrix_get_bit(struct bit_matrix* map, uint16_t x, uint16_t y)
{
    uint32_t index = map->dimensions.columns * y + x;
    struct div div = my_div(index, 8);
    uint8_t row = map->row[div.quotient];
    uint8_t mask = 1 << div.remainder;
    uint8_t masked_row = row & mask;
    uint8_t bit = masked_row >> div.remainder;
    return bit;
}

void bit_matrix_deconstruct(struct bit_matrix* map)
{
    free(map->row);
    free(map->vtable);
    free(map);
}

void bit_matrix_initialize(struct bit_matrix* map,
                           struct dimensions dimensions)
{
    map->dimensions = dimensions;
    uint32_t product = map->dimensions.product(&map->dimensions);
    uint32_t bytes_number = ceiling_divide(product, 8);
    map->row = malloc(bytes_number);
    if (!map->row) my_perror("Cannot allocate map->row");
    map->vtable = malloc(sizeof(struct bit_matrix_vtable));
    map->vtable->set_bit = &bit_matrix_set_bit;
    map->vtable->get_bit = &bit_matrix_get_bit;
    map->vtable->initialize = &bit_matrix_initialize;
    map->vtable->deconstruct = &bit_matrix_deconstruct;
    map->fill = &fill_bit_map;
}
