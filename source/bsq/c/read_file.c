#include "read_file.h"

void read_file(int file_descriptor)
{
    unsigned page_size = 4096;
    unsigned buffer_size = 32 * page_size;
    char* buffer_string = malloc(buffer_size);
    int read_size = read(file_descriptor, buffer_string, buffer_size);
    struct dimensions dimensions = {0, 0};
    if (read_size > 0)
    {
        struct string buffer = {buffer_string, read_size};
        dimensions = get_dimensions(buffer);
        my_printf("rows - %d, columns - %d\n", dimensions.rows, dimensions.columns);
    }
    else if (read_size == -1)
    {
        my_perror("Cannot read file");
    }
}
