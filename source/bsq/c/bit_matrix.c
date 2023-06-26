#include "bit_matrix.h"

void bit_matrix_set_bit(struct bit_matrix* map, uint16_t x, uint16_t y, bool value)
{
    if (value)
    {
        map->row[x] |= 1 << y;
    }
    else
    {
        map->row[x] &= ~(1 << y);
    }
}

uint8_t bit_matrix_get_bit(struct bit_matrix* map, uint16_t x, uint16_t y)
{
    uint8_t row = map->row[x];
    uint8_t mask = 1 << y;
    uint8_t masked_row = row & mask;
    uint8_t bit = masked_row >> y;
    return bit;
}

void bit_matrix_initialize(struct bit_matrix* map,
                           struct dimensions dimensions)
{
    map->dimensions = dimensions;
    uint32_t product = map->dimensions.product(&map->dimensions);
    uint32_t bytes_number = ceiling_divide(product, 8);
    my_printf("bytes_number - %d\n", bytes_number);
    map->row = malloc(bytes_number);
    if (!map->row) my_perror("Cannot allocate map->row");
    map->vtable = malloc(sizeof(struct bit_matrix_vtable));
    map->vtable->set_bit = &bit_matrix_set_bit;
    map->vtable->get_bit = &bit_matrix_get_bit;
    map->vtable->initialize = &bit_matrix_initialize;
    map->fill = &fill_bit_map;
}
