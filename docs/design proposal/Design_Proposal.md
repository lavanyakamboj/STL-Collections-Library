# Design Proposal

## Project Overview

The goal of this project is to build a reusable Collections Library consisting of **Dynamic Array, LinkedList, and HashMap**.

## Design Objectives

- Learn manual memory management.
- Understand dynamic allocation using new and `delete`.
- Build reusable template-based data structures.
- Analyse performance and complexity trade-offs.

---

## Executive Summary

STL Library is an implementation of core STL containers built without using the C++ Standard Template Library. The project focuses on understanding memory management, templates, data structures, and algorithmic complexity.

---

# Dynamic Array

Elements are stored dynamically and when the size == capacity the capacity of the dynamic array is doubled.

**Initial Capacity = 4**

Initial capacity is 4 to keep a balance between memory use and resizing. If it is too small like 1 or 2, it will resize again and again (1 → 2 → 4 → 8) which is slow. If it is too large like 10 or 20, then extra memory gets wasted when we store only a few elements.

### Resizing Rule

When `size == capacity`:

```cpp
newCapacity = capacity * 2;
```

We double the capacity because it makes resizing happen less often. If we use 1.5×, the array will resize more frequently and slow down the program.

---

## Template Declaration

```cpp
template<typename T>
```

template is used to make dynamic array to use the data types int, float, char, or even user-defined types. It makes the class reusable for different kinds of data.

---

## Important Methods

### DynamicArray() → O(1)

**Constructor** - Initializes the array with initial capacity and sets size to 0.

**Why O(1)** – only used for initialization of size, capacity, fixed memory allocation.

### ~DynamicArray() → O(n)

**Destructor** - Frees dynamically allocated memory to avoid memory leaks.

`delete[] data` destroys all n elements before freeing the memory block, so the work grows linearly with the number of elements.

**Time Complexity:** O(n)

### DynamicArray(const DynamicArray& other) → O(n)

Creates a deep copy of another DynamicArray.

Copy all the elements of an array into a new array taking O(n) time complexity.

### operator=(const DynamicArray& other) → O(n)

Handles deep copy assignment between objects.

Copy all the elements of an array into an existing array giving O(n) time.

### append() → O(1) amortized, O(n) worst-case

Adds an element at the end.

Resizing is not occurred every time it only occurs sometime causing O(n), otherwise just insert at end giving O(1).
![amortised](amortised.jpg)

### insert() → O(n)

Inserts an element at a specific position by shifting elements to the right and shifting gave O(n) time.

### remove() → O(n)

Deletes an element and shifts remaining elements this gave O(n).

### get() → O(1)

Returns element at a given index in constant time and we can access element at any particular index directly.

---

## Other Methods

We can also use these methods:

- set()
- size()
- capacity()
- isEmpty()
- Clear()
- contains()
- find()

---

## Memory Representation

![dynamic_array](dynamic_array.jpg)

---

# LinkedList

Elements are stored in the Nodes. Each node have a value and the pointer to the next node.

We will use **Singley linked list** here because if we use the doubly linked list extra previous pointer increase memory usage. So, we will use Singley linked list to save memory.

---

## Template Declaration

```cpp
template<typename T>
```

template is used to make linked list use the data types int, float, char, or even user-defined types. It makes the class reusable for different kinds of data.

---
## LinkedList Important Methods

| Method | Description | Time Complexity |
|----------|-------------|----------------|
| `LinkedList()` | Create empty list | **O(1)** – Initializes head, tail, and size. Initialization takes constant time. |
| `~LinkedList()` | Destroy list and free memory | **O(n)** – Traverses all nodes and deletes them one by one. |
| `LinkedList(const LinkedList& other)` | Deep copy constructor | **O(n)** – Copies every node from another list into a new list and requires traversal of the entire list. |
| `operator=(const LinkedList& other)` | Deep copy assignment | **O(n)** – Deletes old nodes and copies all nodes from the other list. |
| `insertFront(T value)` | Insert at head | **O(1)** – Updates the head pointer. No traversal is required. |
| `insertBack(T value)` | Insert at tail | **O(1)** – Updates the tail pointer. No traversal is required. |
| `remove(int index)` | Remove node at position | **O(n)** – May need to traverse the list to reach the specified index before deletion. |
| `get(int index)` | Access element at index | **O(n)** – Must traverse from the head node to reach the required index. |
| `isEmpty()` | Check if list is empty | **O(1)** – Only checks whether `head == nullptr`. |

## Additional Methods we can also implement

- deleteFront()
- deleteBack()
- insert(int index, T value)
- size()
- clear()
- find(T value)
- contains(T value)
- search(T value)
- set(int index, T value)
- display()

---

## Data Members

```cpp
Node<T>* head;
Node<T>* tail;
int currentSize;
```

---

## Memory Representation

![Linked_list](Linked_list.jpg)

---

# HashMap

Store data in key-value pairs.

### Initial Buckets = `8`
```text
We start with 8 buckets because it gives enough space to store data and keeps the number of collisions low. If the bucket size is too small, many elements may go into the same bucket, causing more collisions and making searching slower.
```
### Collision Handling
Separate Chaining
```text
We use Separate Chaining because collisions can be handled easily by storing multiple elements in the same bucket using a linked list.It also makes deletion and implementation simpler compared to Linear Probing.
```

### Load Factor

```cpp
Load Factor = size / bucketCount
```

Load factor threshold:

```cpp
0.75
```

When threshold exceeds:

```cpp
bucketCount *= 2
```

### Why 0.75?

We use 0.75 because it gives a balance between space and speed. If we use 1, too many elements cause collisions and slow down the HashMap and if we use 0.5, resizing is early and waste memory.

### Why Double Bucket Size?

We double the bucket size to reduce collisions when the data increases. More buckets means elements are spread out better, so fewer collisions happen and performance is fast. It also avoids frequent resizing.

---

## Template Declaration

```cpp
template<typename K, typename V>
```

`template<typename K, typename V>` is used to make HashMap generic so it can store any type of key and value. It makes the same class reusable for different data types like int, string, etc.

---

## HashMap Important Methods
## HashMap Important Methods

| Method | Description | Time Complexity |
|----------|-------------|----------------|
| `HashMap()` | Initialize buckets | **O(1)** – Only initializes buckets and member variables. |
| `~HashMap()` | Destroy all entries | **O(n)** – Deletes all key-value pairs stored in the HashMap. |
| `HashMap(const HashMap& other)` | Deep copy constructor | **O(n)** – Copies every key-value pair from the original HashMap into a new HashMap. |
| `operator=(const HashMap& other)` | Deep copy assignment | **O(n)** – First deletes existing elements and then copies all key-value pairs from the other HashMap. |
| `set(K key, V value)` | Insert or update key-value pair | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, a linear search through the bucket chain may be required. |
| `get(K key)` | Retrieve value by key | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, the bucket chain may need to be searched linearly. |
| `remove(K key)` | Delete key-value pair | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, a linear search is needed before deleting the key-value pair. |
| `exists(K key)` | Check whether a key exists | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, the bucket chain may need to be searched linearly. |
| `rehash()` | Rebuild HashMap with larger bucket array | **O(n)** – All existing key-value pairs must be rehashed and inserted into the new bucket array. |

## Additional Methods (Optional / Extension Features)

- find(K key)
- size()
- isEmpty()
- clear()
- loadFactor()
- bucketCount()

---

## Bucket Node

```cpp
template<typename K, typename V>

struct Entry
{
    K key;
    V value;
    Entry* next;
};
```

Here key and value hold the data, and next connects entries when collisions happen.

---

## Memory Representation

![HashMap](HashMap.jpg)

---

## Hash Functions

```cpp
size_t hashKey(const K& key);
```
## Hash Functions

| Type | Hash Method | Logic |
|------|-------------|--------|
| `int` | Value Modulo Bucket Count | `int hash = value % bucketCount;` |
| `char` | ASCII Value | `static_cast<size_t>(key) % bucketCount;` |
| `string` | Polynomial Rolling Hash | `size_t hash = 0;`<br>`hash = hash * 31 + ch;`<br>`hash = hash % bucketCount;` |
| `custom class` | User provides `hash()` function | `hash = userProvidedHash(key) % bucketCount;` |
---

# Error Handling

## Error Handling

| Error Condition | How It Is Handled | Reason |
|----------------|------------------|---------|
| Invalid Array Index | Show **"Invalid Index"** message and stop the operation. | Prevents accessing a position that does not exist in the array. |
| Empty List Delete | Show **"List is Empty"** message and do not delete anything. | Prevents deleting a node when the list has no elements. |
| Missing HashMap Key | Show **"Key Not Found"** message and stop the operation. | Prevents accessing or removing data that is not present. |
| Memory Allocation Failure | Show **"Memory Allocation Failed"** message and handle the exception safely. | Prevents the program from crashing when memory is unavailable. |
---

# System Architecture

![SystemArchitecture](SystemArchitecture.jpg)

---

# Design Decisions and Trade-Offs

## DynamicArray

### Considered

- Increase by 1.5
- Double Capacity

### Selected

Double Capacity

### Reason

Provides average O(1) append.

---

## LinkedList

### Considered

- Doubly Linked List
- Singly Linked List

### Selected

Singly Linked List

### Reason

Less memory consumption.

---

## HashMap

### Considered

- Open Addressing
- Separate Chaining

### Selected

Separate Chaining

### Reason

- Easier deletion.
- Simpler implementation.

---

# Testing Plan

## DynamicArray

- Append until capacity doubles — verify resize works correctly.
- Insert and remove at index 0, middle, and last position.
- Call get() with an invalid index — verify error message prints.
- Copy constructor test — change original, confirm copy is not affected.

---

## LinkedList

- insertFront and deleteFront on an empty list.
- insertBack and verify tail pointer updates correctly.
- Delete from a list with only one node — head and tail both become null.
- Copy constructor test — change original, confirm copy is independent.

---

## HashMap

- Insert two keys that hash to the same bucket — verify chaining works.
- Insert entries until load factor reaches 0.75 — verify rehash triggers.
- Call get() on a key that does not exist — verify error message prints.
- Remove a key from the middle of a chain — verify chain stays intact.

---
