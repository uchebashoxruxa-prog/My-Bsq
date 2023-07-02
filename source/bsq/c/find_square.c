#include "find_square.h"

// Returns the smallest of the two values.
int min(int first, int second)
{
    int smallest = first;
    if (second < first) smallest = second;
    return smallest;
}

// The algorithm function obtains a bit of the bitmap, adds one to it and the
// minimum of the three surrounding cells containing minimums from the previous
// iterations. Saves the result into the caller's string. Updates the largest
// found size in the caller's structure.
void find_square_inner_loop(struct bit_matrix* map, struct largest_square* pack,
                            uint16_t i, uint16_t* square, uint16_t* spare)
{
    for (uint16_t j = 0; j < map->dimensions.base.columns; j++)
    {
        int current = map->vtable->get_bit(map, j, i);
        if (current && j)
        {
            current = 1 + min(square[j - 1], min(spare[j - 1], spare[j]));
        }
        if (current > pack->side)
        {
            pack->side = current;
            pack->base.columns = j;
            pack->base.rows = i;
        }
        square[j] = current;
    }
}

// Allocates two helper strings and swaps them after each helper function call.
struct largest_square find_square(struct bit_matrix* map)
{
    uint16_t* square = calloc(map->dimensions.base.columns, sizeof(uint16_t));
    uint16_t* spare = calloc(map->dimensions.base.columns, sizeof(uint16_t));
    struct dimensions_base base = {0, 0};
    struct largest_square pack = {base, 0};
    for (uint16_t i = 0; i < map->dimensions.base.rows; i++)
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
