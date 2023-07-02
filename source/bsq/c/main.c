/*Copyright (C) 2023 Timur Timak

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU Affero General Public License as
published by the Free Software Foundation, either version 3 of the
License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public
License along with this program. If not, see
<https://www.gnu.org/licenses/>. */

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

// Opens and reads the file, finds and prints the square.
int main(int argc, char** argv)
{
    if ((check_arguments(argc)))
    {
        int file_descriptor = get_file_descriptor(argv[1]);
        if (file_descriptor != -1)
        {
            struct bit_matrix* map = read_file(file_descriptor);
            close(file_descriptor);
            if (map)
            {
                struct largest_square pack = find_square(map);
                print_bit_map(map, pack);
                map->vtable->deconstruct(map);
            }
        }
    }
    return 0;
}
