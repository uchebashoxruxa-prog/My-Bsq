#include "find_square.h"

int min(int ant, int bee)
{
    int cat = ant;
    if (bee < ant) cat = bee;
    return cat;
}

void find_square_inner_loop(struct bit_matrix* map, struct largest_square* pack,
                            uint16_t i, uint16_t* square, uint16_t* spare)
{
    for (uint16_t j = 0; j < map->dimensions.columns; j++)
    {
        int current = map->vtable->get_bit(map, j, i);
        if (current && j)
        {
            current = 1 + min(square[j - 1], min(spare[j - 1], spare[j]));
        }
        if (current > pack->side)
        {
            pack->side = current;
            pack->x = j;
            pack->y = i;
        }
        square[j] = current;
    }
}

struct largest_square find_square(struct bit_matrix* map)
{
    uint16_t* square = calloc(map->dimensions.columns, sizeof(uint16_t));
    uint16_t* spare = calloc(map->dimensions.columns, sizeof(uint16_t));
    struct largest_square pack = {0, 0, 0};
    for (uint16_t i = 0; i < map->dimensions.rows; i++)
    {
        find_square_inner_loop(map, &pack, i, square, spare);
        uint16_t* swap = square;
        square = spare;
        spare = swap;
    }
    free(square);
    free(spare);
    return pack;
}
