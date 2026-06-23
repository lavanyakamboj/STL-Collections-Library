# Session 1

**Date:** June 23  
**Duration:** 90 minutes

## Goal
Understand manual memory management using `malloc`, `calloc`, `free`, `constructors`, and `destructors`.

## Problem Encountered
Confusion about how manual memory management works and how to properly use malloc, calloc, and free in programs.

## What I Tried
I studied and researched how `malloc`, `calloc`, and `free` work in C/C++. I also tried to understand how memory is allocated and released manually.

## Outcome
Gained a basic understanding of dynamic memory allocation and deallocation. Understood how memory is managed manually and how constructors and destructors relate to resource handling.



# Session 2

**Date:** June 23  
**Duration:** 80 minutes

## Goal
To understand Placement New and learn how to call constructors and destructors manually.

## Problem Encountered
`malloc()` worked correctly with simple data types like `int`, `float`, and `char`. However, when I used it with `std::string`, it caused problems because `malloc()` only allocates memory and does not call the constructor. As a result, the string object was not properly initialized.

## What I Tried
I studied how Placement New works and learned how it can be used to call a constructor on memory allocated by `malloc()`.

## Outcome
I understood the difference between memory allocation and object initialization. I learned that:
- `malloc()` only allocates raw memory.
- Constructors are not called by `malloc()`.
- Placement New can be used to manually call a constructor on allocated memory.
- When using Placement New, the destructor must also be called manually before freeing the memory.

