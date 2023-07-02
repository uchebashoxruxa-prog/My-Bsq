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

#include "tree_insert.h"

tree_t* insert(tree_t* old, tree_t* new)
{
    if (old == NULL || old == to_p(get_bins().tree_size))
    {
        old = new;
    }
    else if (new->offset < old->offset)
    {
        old->left = to_i(insert(to_p(old->left), new));
        to_p(old->left)->parent = to_i(old);
    }
    else if (new->offset > old->offset)
    {
        old->right = to_i(insert(to_p(old->right), new));
        to_p(old->right)->parent = to_i(old);
    }
    return old;
}
