# Design Proposal

## Project Overview
The goal of this project is to build a reusable Collections Library consisting of **Dynamic Array, LinkedList, and HashMap**.

---

## Design Objectives
- Learn manual memory management.
- Understand dynamic allocation using `new` and `delete`.
- Build reusable template-based data structures.
- Analyse performance and complexity trade-offs.

---

## Executive Summary
STL Library is an implementation of core STL containers built without using the C++ Standard Template Library. The project focuses on understanding memory management, templates, data structures, and algorithmic complexity.

---

# Dynamic Array

## Overview
Elements are stored dynamically and when the size == capacity the capacity of the dynamic array is doubled.

### Initial Capacity = 4
Initial capacity is 4 to keep a balance between memory use and resizing. If it is too small like 1 or 2, it will resize again and again (1 → 2 → 4 → 8) which is slow. If it is too large like 10 or 20, then extra memory gets wasted when we store only a few elements.

### Resizing Strategy
When `size == capacity` → `newCapacity = capacity × 2`

We double the capacity because it makes resizing happen less often. If we use 1.5×, the array will resize more frequently and slow down the program.

## Template Declaration
```cpp
template<typename T>
```

Template is used to make dynamic array use data types such as int, float, char, or user-defined types.

## Important Methods

| Method | Complexity | Description |
|----------|----------|----------|
| DynamicArray() | O(1) | Constructor |
| ~DynamicArray() | O(n) | Destructor |
| DynamicArray(const DynamicArray& other) | O(n) | Deep copy constructor |
| operator=(const DynamicArray& other) | O(n) | Deep copy assignment |
| append() | O(1) avg, O(n) worst | Add element |
| insert() | O(n) | Insert at position |
| remove() | O(n) | Delete element |
| get() | O(1) | Access element |

### Other Methods (that can also be implemented)
`set()`, `size()`, `capacity()`, `isEmpty()`, `clear()`, `contains()`, `find()`

## Memory Representation
![DynamicArray](dynamic_array.jpg)

---

# LinkedList

## Overview
Elements are stored in nodes. Each node contains a value and a pointer to the next node.

### Design Choice
We use a **Singly Linked List** because a doubly linked list requires an extra previous pointer which increases memory usage.

## Template Declaration
```cpp
template<typename T>
```

## Important Methods

| Method | Complexity | Description |
|----------|----------|----------|
| LinkedList() | O(1) | Create empty list |
| ~LinkedList() | O(n) | Destroy list |
| LinkedList(const LinkedList& other) | O(n) | Deep copy constructor |
| operator=(const LinkedList& other) | O(n) | Deep copy assignment |
| insertFront(T value) | O(1) | Insert at head |
| insertBack(T value) | O(1) | Insert at tail |
| remove(int index) | O(n) | Remove node |
| get(int index) | O(n) | Access node |
| isEmpty() | O(1) | Check empty |

### Other Methods(that can also be implemented)
- deleteFront()
- deleteBack()
- insert(int index, T value)
- size()
- clear()
- find()
- contains()
- search()
- set()
- display()

### Data Members
```cpp
Node<T>* head;
Node<T>* tail;
int currentSize;
```

## Memory Representation
![LinkedList](Linked_list.jpg)

---

# HashMap

## Overview
Store data in key-value pairs.

### Initial Buckets
`8`
```text
We start with 8 buckets because it gives enough space to store data and keeps the number of collisions low. If the bucket size is too small, many elements may go into the same bucket, causing more collisions and making searching slower.
```
### Collision Handling
Separate Chaining
```text
We use Separate Chaining because collisions can be handled easily by storing multiple elements in the same bucket using a linked list.It also makes deletion and implementation simpler compared to Linear Probing.
```

### Load Factor
```text
Load Factor = size / bucketCount
Threshold = 0.75
bucketCount *= 2
```

### Why 0.75?
Provides a balance between memory usage and performance.

### Why Double Buckets Count?
Reduces collisions and avoids frequent resizing.

## Template Declaration
```cpp
template<typename K, typename V>
```

## Important Methods

| Method | Complexity | Description |
|----------|----------|----------|
| HashMap() | O(1) | Initialize buckets |
| ~HashMap() | O(n) | Destroy entries |
| HashMap(const HashMap& other) | O(n) | Deep copy constructor |
| operator=(const HashMap& other) | O(n) | Deep copy assignment |
| set() | O(1) avg | Insert/Update |
| get() | O(1) avg | Retrieve value |
| remove() | O(1) avg | Delete key |
| exists() | O(1) avg | Check key |

### Other Methods(that can also be implemented)
find(), size(), isEmpty(), clear(), loadFactor(), bucketCount(), rehash()

## Bucket Node Structure

```cpp
template<typename K, typename V>
struct Entry
{
    K key;
    V value;
    Entry* next;
};
```

## Memory Representation
![HashMap](HashMap.jpg)

## Hash Functions

```cpp
size_t hashKey(const K& key);
```

| Type | Hash Method |
|------|-------------|
| int | value % bucketCount |
| char | ASCII value |
| string | Polynomial rolling hash |
| custom class | User-defined hash() |

---

# Error Handling

| Operation | Action |
|------------|--------|
| Invalid Array Index | Print "Invalid Index" |
| Empty List Delete | Print suitable error message |
| Missing HashMap Key | Print suitable error message |
| Memory Allocation Failure | Handle gracefully |

---

# System Architecture

![System Architecture](SystemArchitecture.jpg)

---

# Design Decisions and Trade-Offs

## DynamicArray
- Considered: Increase by 1.5× and Double Capacity
- Selected: Double Capacity
- Reason: Provides average O(1) append

## LinkedList
- Considered: Doubly Linked List and Singly Linked List
- Selected: Singly Linked List
- Reason: Less memory consumption

## HashMap
- Considered: Open Addressing and Separate Chaining
- Selected: Separate Chaining
- Reason:
  - Easier deletion
  - Simpler implementation

---

# Testing Plan

## DynamicArray
- Append until capacity doubles
- Insert and remove at index 0, middle, and last position
- Call get() with invalid index
- Copy constructor test

## LinkedList
- insertFront and deleteFront on empty list
- insertBack and verify tail update
- Delete from single-node list
- Copy constructor test

## HashMap
- Verify collision chaining
- Verify rehash at load factor 0.75
- Verify missing key handling
- Remove key from middle of chain
