#include "get_columns.h"

// Iteratively checks the second line of the file and writes the number of
// characters in it to a variable of the caller.
bool check_first_row(struct string buffer, uint16_t* columns_size,
                     uint16_t rows_number)
{
    bool file_correct = true;
    uint16_t i = *columns_size;  // Sets the offset.
    *columns_size = 0;
    while (buffer.string[i] != '\n' && i < buffer.size && file_correct)
    {
        if (buffer.string[i] == '.' || buffer.string[i] == 'o')
        {
            columns_size[0] += 1;
        }
        else
        {
            file_correct = false;
        }
        i++;
    }
    if (rows_number > 1 && buffer.string[i] != '\n') file_correct = false;
    return file_correct;
}

// Fills the dimensions structure with the number of columns from the helper
// and the number of rows from the caller.
struct dimensions get_columns(struct string rows, struct string buffer)
{
    struct dimensions_base base = {0, 0};
    struct dimensions dimensions = {base, &dimensions_product};
    int rows_number = my_atoi(rows.string);
    if (rows_number != 0)
    {
        int offset = my_strlen(rows.string) + 1;
        uint16_t columns_number = offset;
        if (check_first_row(buffer, &columns_number, rows_number))
        {
            dimensions.base.rows = rows_number;
            dimensions.base.columns = columns_number;
        }
        else
        {
            my_perror("File's second line broken");
        }
    }
    return dimensions;
}
