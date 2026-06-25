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

<br><br>

# Session 7 — HashMap Core Functions

**Date:** June 24
**Duration:** 90 minutes

---

## Goal

Implement the main HashMap functions and make HashMap work properly with DynamicArray and LinkedList.

---

## Problem Encountered

While implementing HashMap, I got confused about how buckets would be accessed and how data would be stored inside them.

I understood how bucket indexes are calculated, but I was not sure how to:

* Access a bucket from DynamicArray
* Insert data into the correct bucket
* Search for a key inside a bucket
* Update an existing value
* Remove a key-value pair

I also realized that some functions were missing in DynamicArray and LinkedList which were needed by HashMap.

---

## What I Tried

First, I created the HashMap constructor and initialized 8 buckets.

```cpp
HashMap()
{
    bucketCount = 8;
    currentSize = 0;

    for (int i = 0; i < bucketCount; i++)
    {
        buckets.append(LinkedList<Entry>());
    }
}
```

Then I used `getBucketIndex()` to find the correct bucket for a key.

To access a bucket stored inside the DynamicArray, I added and used:

```cpp
buckets.getRef(bucketIndex);
```

After getting the bucket, I traversed the linked list and compared keys one by one.

For insertion, I first checked whether the key already existed. If it existed, I updated the value. Otherwise, I inserted a new entry.

For deletion, I searched for the key and removed the matching entry from the bucket.

I also implemented functions to search, display, and clear data from the HashMap.

---

## Additional Changes

While implementing HashMap, I realized that some functions were still missing in DynamicArray and LinkedList.

### DynamicArray

Added:

```cpp
set()
capacity()
isEmpty()
getRef()
clear()
```

These functions were needed to support HashMap operations.

* `getRef()` was the most important because it allowed me to directly access a bucket stored inside the DynamicArray.
* `clear()` was needed when clearing the entire HashMap.
* `set()` was added for updating elements at a specific index.
* `capacity()` was added to check the current capacity of the DynamicArray.
* `isEmpty()` was added as a helper utility function.

### LinkedList

Added:

```cpp
clear()
```

This function was needed because every bucket in the HashMap is a LinkedList.

When `HashMap::clear()` is called, every bucket also needs to be cleared, so a LinkedList `clear()` function was required.

---

## Outcome

Implemented the following HashMap functions:

```cpp
insert()
containsKey()
get()
remove()
clear()
display()
```


<br><br>

# Session 8 — HashMap Rehashing and Generic Hash Functions

**Date:** June 25
**Duration:** ~60 minutes

---

## Goal

Improve the HashMap by adding automatic resizing (rehashing) and support for more key data types.

---

## Problem Encountered

The basic HashMap was working correctly, but I noticed that as more elements were inserted, multiple entries started getting stored in the same bucket. This could increase collisions and make searching slower.

I also realized that my hash functions only supported `int`, `char`, and `string`. Since the HashMap is a template class, it should also work with other primitive types and custom types.

---

## What I Tried

First, I added a **load factor** function to check how full the HashMap is.

```cpp
float loadFactor() const
{
    return static_cast<float>(currentSize) / bucketCount;
}
```

Then I updated the `insert()` function.

After inserting a new key-value pair, I checked whether the load factor had reached **0.75**.

```cpp
if (loadFactor() >= 0.75f)
{
    resize();
}
```

If it reached the limit, the HashMap automatically resized itself.

Next, I implemented the `resize()` function.

Inside this function I:

* Saved the old buckets.
* Doubled the bucket count.
* Cleared the existing buckets.
* Created new empty buckets.
* Reinserted every old key-value pair into the new buckets.

This recalculates the bucket index for every key, which is called **rehashing**.

---

## Additional Changes

I also improved the hash functions.

Added hash functions for:

```cpp
int
char
float
double
long long
string
```

For `float` and `double`, I used `std::memcpy()` to read their binary representation before generating the hash value.

I also added a default template hash function.

```cpp
template <typename T>
size_t hashFunction(const T &key)
```

This allows the HashMap to work with unsupported or custom data types by generating a hash from the object's bytes.

---

## Outcome

The HashMap now supports:

```cpp
loadFactor()
resize()
hashFunction(int)
hashFunction(char)
hashFunction(float)
hashFunction(double)
hashFunction(long long)
hashFunction(string)
hashFunction(const T&)
```

The HashMap is now more efficient because it automatically resizes when it becomes too full, reducing collisions. It is also more generic since it supports more key types instead of only `int`, `char`, and `string`.
