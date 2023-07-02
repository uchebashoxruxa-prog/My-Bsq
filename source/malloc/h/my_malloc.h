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

#ifndef MY_BSQ_SOURCE_MALLOC_H_MY_MALLOC_H
#define MY_BSQ_SOURCE_MALLOC_H_MY_MALLOC_H

#include <sys/mman.h>
#include <stdio.h>

#include "structures.h"
#include "chunks.h"
#include "bins.h"

void* my_malloc(size_t size);

void* malloc_chunk(size_t size);

void* malloc_bin(size_t size);

#endif  // MY_BSQ_SOURCE_MALLOC_H_MY_MALLOC_H
