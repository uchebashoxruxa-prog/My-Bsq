#include "read_file.h"

// Keeps track of the read amount in a variable of the caller, performs
// the initial and routine writes to the structure.
struct bit_matrix* buffering(struct bit_matrix* map, struct string buffer,
                             uint32_t* read_amount)
{
    int32_t read_size = buffer.size;
    if (!*read_amount)
    {
        struct dimensions dimensions = get_dimensions(buffer);
        map = bit_matrix_initialize(map, dimensions);
        int i = 0;
        while (buffer.string[i] != '\n') i++;
        read_size -= i + 1;
    }
    if (map && map->dimensions.base.rows > 0 && map->row)
    {
        map->fill(map, buffer, *read_amount);
    }
    *read_amount += read_size;
    return map;
}

// Defines the page size, allocates the reading buffer, reads the file until
// the end, saving it to the bit_matrix structure.
struct bit_matrix* read_file(int file_descriptor)
{
    struct bit_matrix* map = NULL;
    unsigned page_size = 4096;
    unsigned buffer_size = 15 * page_size;
    char* buffer_string = malloc(buffer_size);
    int32_t read_size = 0;
    uint32_t read_amount = 0;
    while ((read_size = read(file_descriptor, buffer_string, buffer_size)) > 0)
    {
        struct string buffer = {buffer_string, read_size};
        map = buffering(map, buffer, &read_amount);
    }
    free(buffer_string);
    if (read_size == -1)
    {
        my_perror("Cannot read file");
    }
    return map;
}
