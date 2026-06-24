# Session 1 : Dynamic Array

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

<br><br>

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

<br><br>


# Session 3 : Linked List 

## Date: June 23  
**Duration:** 45 minutes  

---

## Goal  
Implement `insertFront()`, `insertBack()`,`display()` for the singley linked list 

---

## Problem Encountered  
`insertBack()` crashed when the list was empty — I forgot to handle the case where `head` is `nullptr` before trying to traverse.

---

## What I Tried  

- Added an `if (!head)` check at the start of `insertBack()` to set `head = node` directly when the list is empty.  
- Used the `while (curr->next != nullptr)` loop to walk to the last node when the list is not empty.  
- Tested inserting one element first, then multiple elements using `insertBack()`.

---

## Outcome  
Both functions now work correctly.

- `insertFront()` adds elements in reverse order  
- `insertBack()` maintains insertion order  
- `currentSize` increments properly in both cases  

<br><br>

# Session 4 : Linked List  
## Date: June 24  
**Duration:**  60 minutes  

---

## Goal  
Add `tail pointer`, `remove()`, `get()`, `copy constructor` and `copy assignment` to the linked list.

---

## Problems Encountered  

### Problem 1 — `insertBack()` was slow  
Earlier I was going through the whole list every time to reach the last node.  
I added a **tail pointer** so now it directly points to the last node and insertBack() works without looping.

---

### Problem 2 — destroyAll() issue  
After deleting the list, tail was not set to nullptr.  
So even after cleanup, tail was pointing to invalid memory.

---

## What I Tried  

- Added tail pointer and updated it in insert and remove functions  
- Made sure tail is updated when last node is removed  
- Wrote getNode() helper to avoid repeating traversal code   

---

## Outcome  

- insertBack() is now fast (no loop, O(1))  
- remove() works correctly in all cases  
- get() works properly and returns reference    
- No memory issues and destructor cleans everything properly  


<br><br>

# Session 5 : Linked List Concept + Dynamic Array Remove Bug Fix

**Date:** June 24  
**Duration:** ~50 minutes  

## Goal

Understand how insertion works in a linked list (at a particular index) and fix a bug in Dynamic Array remove() function.

## Problem Encountered
In Linked List, I did not actually write the insert function for a particular index, but I tried to understand how insertion at a specific index works and then implemented that logic.  
In Dynamic Array remove(), there was a bug where destructor was being called in the wrong way and causing issues during shifting of elements.

## What I Tried
I understood the idea of moving through the linked list step by step to reach the correct index and how nodes connect with pointers. (No full function implemented)

In Dynamic Array, I checked this buggy code:

data[i].~T();                  
new (&data[i]) T(data[i + 1]); 
data[i].~T();

I realized destructor was being called twice, which was wrong.

I fixed it by removing the extra destructor call:

data[i].~T();                  
new (&data[i]) T(data[i + 1]); 

## Outcome
Understood the idea of insertion  in middle in a linked list  (how traversal and linking works).  
Fixed a problem in Dynamic Array remove() where destructor was being called multiple times.  
Learned that in placement new operations, destructor should not be called extra times or it breaks memory handling.

<br><br>

# Session 6 — Hash Map Functions

**Date:** June 24  
**Duration:** ~60 minutes  

---

## Goal
Understand how hash functions work for different key types (int, char, string) and implement basic HashMap helper functions like:
- `hashFunction`
- `getBucketIndex`
- `size()`
- `isEmpty()`

---

## Problem Encountered
I was confused about what hash function I should use for different data types like `int`, `char`, and `string`. I also didn’t understand where to apply `% bucketCount` and how bucket indexing actually works.

---

## What I Tried
- I tried writing separate hash functions for `int`, `char`, and `string`
- For `int`, I used `key % bucketCount`
- For `char`, I converted it into `unsigned char`
- For `string`, I used a loop with `hash = hash * 31 + key[i]`
- I tried calling `hashFunction(key)` directly inside `getBucketIndex`
- I added `size()` and `isEmpty()` to track number of elements in the map

---

## Outcome
- Learned how to write basic hash functions for `int`, `char`, and `string`
- Implemented:
  - `size()` → returns number of elements
  - `isEmpty()` → checks if map is empty
- Got clarity on separation between:
  - hashing logic
  - bucket indexing logic

---
