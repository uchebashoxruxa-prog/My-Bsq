#include "read_file.h"

struct bit_matrix* read_file(int file_descriptor)
{
    struct bit_matrix* map = NULL;
    unsigned page_size = 4096;
    unsigned buffer_size = 32 * page_size;
    char* buffer_string = malloc(buffer_size);
    int read_size = read(file_descriptor, buffer_string, buffer_size);
    if (read_size > 0)
    {
        struct string buffer = {buffer_string, read_size};
        struct dimensions dimensions = get_dimensions(buffer);
        if (dimensions.rows > 0)
        {
            struct bit_matrix* map = malloc(sizeof(struct bit_matrix));
            bit_matrix_initialize(map, dimensions);
            if(map->row)
            {
                map->fill(map, buffer);
                print_bit_map(map);
            }
        }
    }
    else if (read_size == -1)
    {
        my_perror("Cannot read file");
    }
    return map;
}
