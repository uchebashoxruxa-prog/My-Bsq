# Welcome to My Bsq
***

## Task
To find the biggest empty square in a two dimensional map dotted with obstacles.

## Description
We use iterative dynamic programming approach of bottom-up, tabulation variety\
to solve this variation of the longest common substring problem. We couldn't\
find any generalized parallelization technique, therefore we used a widely\
known and probably the best performing sequential algorithm that works in\
O(rows * columns) time. We store previous solutions in a row sized array,\
so we make use of O(columns) auxiliary space.\
In a review of another project from 2021 we can see execution time measured\
by a test system - 0.474 seconds. Gandalf measures our time as 0.025 seconds.

We explore the object oriented approach to program writing in this project.\
We have inheritance of dimensions and coordinates structures from the common\
base.\
We have function pointers in a vitual table to save space, which allows for\
polymorphism - structure bit_matrix can be both constructor and\
destructor, both reader and writer to its data members, depending on\
how you invoke it.

We used doxygen to draw the structures hierarchy, and tceetree to draw the\
callgraph, although function pointers pose a challenge for our future\
documentation attempts.

We read file in 15 pages chunks so that reading large files is fast and\
our int32_t variable doesn't overflow. Any single dimension of the map is\
artificially limited to 2^16 cells.

We don't use our previous work on readline to speed up the process.\
With a separate readline we would have to traverse the array twice.

We test our previous work on memory allocator to find, fix and learn on past\
mistakes.

Although we could have removed unused functions and structures from our library\
to reduce the executable's size, we want to learn how a complex project behaves\
and how to handle arising deviations.

## Installation
Obtain a copy of the project and run make in the root directory.
It will create a my_bsq executable.

## Usage
Run tests.sh from scripts folder to create test maps.
Run my_bsq with a map as argument to find the largest square.
```
$>./scripts/tests.sh
$>./my_bsq maps/10x10.txt
```

### The Core Team
Timur Timak/
Shoxrux Xamrayev

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px'></span>
