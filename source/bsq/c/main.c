#include "main.h"

bool check_arguments(int argument_counter)
{
    bool boolean = true;
    if (argument_counter != 2)
    {
        my_printf("Usage: my_bsq maps/10x10.txt\n");
        boolean = false;
    }
    return boolean;
}

int get_file_descriptor(char* filename)
{
    int file_descriptor = open(filename, O_RDONLY);
    if (file_descriptor == -1)
    {
        my_perror("Cannot open file");
    }
    return file_descriptor;
}


int main(int argc, char** argv)
{
    // to do: Initiate result struct.
    if ((check_arguments(argc)))
    {
        int file_descriptor = get_file_descriptor(argv[1]);
        if (file_descriptor != -1)
        {
            // to do: Work with file.
            /* Read file in buffer, check and save the buffer.*/
            struct bit_matrix* map  = read_file(file_descriptor);
            close(file_descriptor);
            if (map)
            {
                print_bit_map(map);
                map->vtable->deconstruct(map);
            }
            // to do: Find the biggest square.
        }
    }
    return 0;
}
