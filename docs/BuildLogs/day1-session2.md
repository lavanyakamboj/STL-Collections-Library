# Session 2 : Dynamic Array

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