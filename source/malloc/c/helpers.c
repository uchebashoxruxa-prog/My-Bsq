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

#include "helpers.h"

int memory_check(void* pointer, int size)
{
    char* pointer_char = (char*)pointer;
    for (int i = 0; i < size; i++)
    {
        printf("%d\n", i);
        pointer_char[i] = 1;
    }
    return 0;
}

void memory_test(int times)
{
    char* a = NULL;
    for (int i = 0; i < times; i++)
    {
        printf("%d\n", i);
        a = my_malloc(1);
        a[0] = 1;
        printf("pointer - %p\n", a);
    }
}

void hang_up()
{
    while (1)
    {
        continue;
    }
}

void calloc_test()
{
    printf("calloc test:\n");
    printf("Allocating string...\n");
    int size = 5;
    char* string = my_calloc(sizeof(char), size);
    for (int i = 0; i < size; i++)
    {
        printf("string[%d] - %d\n", i, (int)string[i]);
    }
    printf("%s\n\n", string);
    my_free(string);
}

void malloc_test()
{
    printf("malloc test:\n");
    printf("Allocating and copying string...\n");
    char* hello_qwasar = "Hello, Qwasar!";
    char* string = my_malloc(strlen(hello_qwasar) + 1);
    strcpy(string, hello_qwasar);
    printf("string - %s\n\n", string);
    my_free(string);
}

void realloc_test()
{
    printf("realloc test:\n");
    printf("Allocating and copying string...\n");
    char* hello = "Hello!";
    char* string = my_malloc(strlen(hello) + 1);
    strcpy(string, hello);
    printf("string - '%s', address - %p\n", string, string);
    printf("Reallocating string...\n");
    char* hello_qwasar = "Hello, Qwasar!";
    string = my_realloc(string, strlen(hello_qwasar) + 1);
    printf("string - '%s', address - %p\n", string, string);
    printf("Copying a new string...\n");
    strcpy(string, hello_qwasar);
    printf("string - '%s', address - %p\n", string, string);
    my_free(string);
}

// Fills the array with pointers to allocations occasionally freeing them.
void hit_or_miss(char** array)
{
    tree_t* record = get_bins().address + get_bins().tree_size;
    int array_size = get_bins().tree_size;
    srand(time(NULL));
    int i = 0;
    int growth = 0;
    while (i < array_size - 1)
    {
        int randy = rand();
        growth = record->size;
        srand((size_t)(get_bins().address + randy + growth));
        int chance = rand() % 2;
        if (chance < 1 || 1)
        {
            array[i] = my_malloc((rand() % array_size) + 1);
        }
        else
        {
            void* pointer = array[rand() % (i + 1)];
            my_free(pointer);
        }
        i++;
    }
}

void free_array(char** array, int array_size)
{
    int i = 0;
    while (i < array_size - 1)
    {
        void* pointer = array[i];
        my_free(pointer);
        i++;
    }
}

void test_my_malloc()
{
    clock_t start = clock();
    bins_t bins = get_bins();
    char* blorb = my_malloc(1);
    my_free(blorb);
    int array_size = bins.tree_size;
    char* array[array_size];
    for (int j = 0; j < array_size; j++)
    {
        array[j] = 0;
    }
    hit_or_miss(array);
    free_array(array, array_size);
    print_tree(array_size);
    print_height();
    clock_t end = clock();
    double elapsed_time = (end - start) / (double)CLOCKS_PER_SEC;
    printf("elapsed time - %f \n", elapsed_time);
}
