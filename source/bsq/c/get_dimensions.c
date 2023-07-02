#include "get_dimensions.h"

bool rows_to_string(struct string rows, struct string buffer)
{
    bool file_broken = false;
    uint16_t i = 0;
    while (buffer.string[i] != '\n' && !file_broken && i <= buffer.size)
    {
        if (buffer.string[i] >= '0' && buffer.string[i] <= '9' &&
            i < rows.size - 1)
        {
            rows.string[i] = buffer.string[i];
        }
        else
        {
            file_broken = true;
        }
        i++;
    }
    rows.string[i] = '\0';
    return file_broken;
}

struct dimensions get_dimensions(struct string buffer)
{
    struct dimensions_base base = {0, 0};
    struct dimensions dimensions = {base, &dimensions_product};
    int int_length = 6;
    char* rows_number = malloc(int_length);
    struct string rows = {rows_number, int_length};
    bool file_broken = rows_to_string(rows, buffer);
    if (!file_broken)
    {
        dimensions = get_columns(rows, buffer);
    }
    else
    {
        my_perror("File's first line broken");
    }
    free(rows_number);
    return dimensions;
}

void print_dimensions(struct dimensions dimensions)
{
    my_printf("rows - %d, columns - %d\n", dimensions.base.rows,
              dimensions.base.columns);
}
