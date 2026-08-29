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

We used templates because we wanted the class to work with different data types. Instead of writing separate classes for int, float, char, string, etc., we write one generic class using templates

---

## Important Methods

# Important Methods

## DynamicArray() → O(1)

**Constructor** – Initializes the array with the default capacity and sets the current size to 0.

**Why O(1)** – It only initializes variables and allocates a fixed amount of memory. The amount of work does not depend on the number of elements.

---

## DynamicArray(int capacity) → O(1)

**Parameterized Constructor** – Creates the array with a user-defined initial capacity.

**Why O(1)** – It performs only one memory allocation and initializes the member variables. No elements are copied.

---

## ~DynamicArray() → O(n)

**Destructor** – Frees the dynamically allocated memory to avoid memory leaks.

Before freeing the memory block, it manually destroys all stored objects. Since every element is destroyed once, the time complexity is **O(n)**.

---

## DynamicArray(const DynamicArray& other) → O(n)

**Copy Constructor** – Creates a deep copy of another DynamicArray.

It allocates a new memory block and copies every element from the original array into the new array. Since all **n** elements are copied, the time complexity is **O(n)**.

---

## operator=(const DynamicArray& other) → O(n)

**Assignment Operator** – Handles deep copy assignment between two DynamicArray objects.

It first destroys the existing elements, frees the old memory, allocates new memory, and copies every element from the other array. Since all **n** elements are copied, the time complexity is **O(n)**.

---

## append() → O(1) amortized, O(n) worst-case

Adds an element at the end of the array.

Normally, the element is inserted at the next available position, which takes **O(1)** time.

If the array becomes full, a larger memory block is allocated and all existing elements are copied into it. This resizing takes **O(n)** time.

Since resizing does not happen on every insertion, the average complexity is **O(1) amortized**.

---

## insert() → O(n)

Inserts an element at a specific index.

All elements after that index must be shifted one position to the right before inserting the new element. Therefore, the time complexity is **O(n)**.

---

## remove() → O(n)

Removes an element from a specific index.

After removing the element, all remaining elements must be shifted one position to the left. This shifting requires **O(n)** time.

---

## get() → O(1)

Returns the element stored at a given index.

Since arrays support direct index access, the required element can be accessed immediately without traversing the array. Therefore, the time complexity is **O(1)**.

---

## set() → O(1)

Updates the value at a given index.

The element is directly replaced using its index, so the operation takes **O(1)** time.

---

## size() → O(1)

Returns the current number of elements stored in the array.

The value is already maintained in the `currentSize` variable, so it can be returned directly in **O(1)** time.

---

## capacity() → O(1)

Returns the current capacity of the array.

Since the capacity is stored in the `currentCapacity` variable, it is returned directly without any computation.

---

## empty() → O(1)

Checks whether the array is empty.

It simply checks whether `currentSize` is equal to 0, which takes constant time.

---

## clear() → O(n)

Removes all elements from the array.

It destroys every stored object one by one and resets the size to 0. Since every element is processed once, the time complexity is **O(n)**.

---

## display() → O(n)

Prints all the elements stored in the array.

Every element is visited exactly once while displaying, so the time complexity is **O(n)**.

---

## resize() → O(n)

Allocates a new memory block with double the previous capacity.

Then all existing elements are copied into the new memory block, the old elements are destroyed, and the old memory is freed. Since all **n** elements are copied, the time complexity is **O(n)**.

---

## destroyElements() → O(n)

Destroys all constructed objects stored in the array.

It manually calls the destructor for every element before the memory is released. Since every element is destroyed once, the time complexity is **O(n)**.

---

## getRef() → O(1)

Returns a reference to the element stored at a given index.

Since the element is accessed directly using its index without any traversal, the time complexity is **O(1)**.

---

## Other Methods

We can also use these methods:

- set()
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


| Method                                | Purpose                            | Time Complexity & Reason                                                                                  |
| ------------------------------------- | ---------------------------------- | --------------------------------------------------------------------------------------------------------- |
| `LinkedList()`                        | Create empty list                  | **O(1)** – Initializes head, tail, and size. Initialization takes constant time.                          |
| `~LinkedList()`                       | Destroy list and free memory       | **O(n)** – Traverses all nodes and deletes them one by one.                                               |
| `LinkedList(const LinkedList& other)` | Deep copy constructor              | **O(n)** – Copies every node from another list into a new list and requires traversal of the entire list. |
| `operator=(const LinkedList& other)`  | Deep copy assignment               | **O(n)** – Deletes old nodes and copies all nodes from the other list.                                    |
| `insertFront(T value)`                | Insert at head                     | **O(1)** – Updates the head pointer. No traversal is required.                                            |
| `insertBack(T value)`                 | Insert at tail                     | **O(1)** – Updates the tail pointer. No traversal is required.                                            |
| `insert(int index, T value)`          | Insert node at a specific position | **O(n)** – May need to traverse the list to reach the given index before inserting the new node.          |
| `remove(int index)`                   | Remove node at position            | **O(n)** – May need to traverse the list to reach the specified index before deletion.                    |
| `get(int index)`                      | Access element at index            | **O(n)** – Must traverse from the head node to reach the required index.                                  |
| `get(int index) const`                | Access element at index (read-only) | **O(n)** – Must traverse from the head node to reach the required index. Returns a constant reference to prevent modification of the element. |
| `display()`                           | Display all elements of the list   | **O(n)** – Traverses the entire list and prints each node.                                                |
| `size()`                              | Return the number of elements      | **O(1)** – Returns the stored `currentSize` variable without traversing the list.                         |
| `clear()`                             | Remove all elements from the list  | **O(n)** – Traverses the entire list and deletes every node one by one.                                   |
| `isEmpty()`                           | Check if list is empty             | **O(1)** – Only checks whether `head == nullptr`.                                                         |

## Additional Methods we can also implement

- deleteFront()
- deleteBack()
- find(T value)
- contains(T value)
- search(T value)
- set(int index, T value)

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
| Method | Purpose | Time Complexity & Reason |
|--------|---------|--------------------------|
| `HashMap()` | Initialize buckets | **O(1)** – Only initializes buckets and member variables. |
| `~HashMap()` | Destroy all entries | **O(n)** – Deletes all key-value pairs stored in the HashMap. |
| `HashMap(const HashMap& other)` | Deep copy constructor | **O(n)** – Copies every key-value pair from the original HashMap into a new HashMap. |
| `operator=(const HashMap& other)` | Deep copy assignment | **O(n)** – First deletes existing elements and then copies all key-value pairs from the other HashMap. |
| `size()` | Return number of key-value pairs | **O(1)** – Returns the stored `currentSize` variable without traversal. |
| `isEmpty()` | Check whether HashMap is empty | **O(1)** – Only checks whether `currentSize == 0`. |
| `insert(K key, V value)` | Insert or update key-value pair | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, the bucket chain may need to be searched linearly. |
| `containsKey(K key)` | Check whether a key exists | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, the bucket chain may need to be searched linearly. |
| `get(K key)` | Retrieve value by key | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, the bucket chain may need to be searched linearly. |
| `remove(K key)` | Delete key-value pair | **O(1) average, O(n) worst-case** – The hash function directly maps the key to a bucket. If many collisions occur, a linear search is needed before deleting the key-value pair. |
| `clear()` | Remove all key-value pairs | **O(n)** – All buckets are cleared and all stored entries are deleted. |
| `display()` | Display all key-value pairs | **O(n + b)** – Traverses all buckets and displays all stored entries. Here `n` is the number of entries and `b` is the number of buckets. |
| `loadFactor()` | Check how full the HashMap is | **O(1)** – Uses `currentSize / bucketCount`, so no traversal is required. |
| `resize()` / `rehash()` | Rebuild HashMap with larger bucket array | **O(n)** – All existing key-value pairs must be rehashed and inserted into the new bucket array. |
| `getBucketIndex(K key)` | Find bucket index for a key | **O(1)** – Calls the hash function and applies modulo with bucket count to find the bucket index. |
| `hashFunction(K key)` | Generate hash value for key | **O(1)** for numeric types, **O(m)** for string/custom objects – Numeric keys are hashed directly, while strings or objects may require reading multiple characters/bytes. |

## Additional Methods (Optional / Extension Features)
- Set(k key)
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
<br><br>
## Hash Functions

| Data Type | Hashing Logic | Implementation |
|-----------|---------------|----------------|
| `int` | Uses the absolute value of the integer as the hash. | `hash = abs(key);` |
| `char` | Converts the character to its ASCII value. | `hash = static_cast<unsigned char>(key);` |
| `float` | Converts the floating-point value into its binary representation and uses those bits as the hash. | `memcpy()` is used to copy the bits into an `unsigned int`. |
| `double` | Converts the double value into its binary representation and uses those bits as the hash. | `memcpy()` is used to copy the bits into an `unsigned long long`. |
| `long long` | Uses the absolute value of the integer as the hash. | `hash = abs(key);` |
| `std::string` | Computes the hash using a polynomial rolling technique. | `hash = hash * 31 + character;` for every character in the string. |
| `Generic / Custom Type` | Reads the object's bytes and computes a hash from them. | Uses `reinterpret_cast<const unsigned char*>(&key)` and computes `hash = hash * 31 + bytes[i]` for every byte of the object. |


---
<br><br>
## Error Handling

| Error Condition | Handling Logic | Implementation |
|-----------------|----------------|----------------|
| `Invalid Index` | Checks whether the given index is within the valid range before performing the operation. | Displays **"Invalid index"** along with the invalid index and the valid range. |
| `Empty Data Structure` | Checks whether the data structure is empty before performing operations such as access or deletion. | Displays **"Cannot perform '<operation>' on empty <structure>"**. |
| `Key Not Found` | Checks whether the requested key exists in the HashMap before accessing or removing it. | Displays **"Key not found"** along with the requested key. |
| `Memory Allocation Failure` | Checks whether dynamic memory allocation succeeds before continuing the operation. | Displays **"Memory allocation failed"** along with the function or operation name. |
| `Out of Bounds Access` | Detects attempts to access memory outside the valid range. | Displays **"Out of bounds access"** along with the function or operation name. |

---
<br><br>
# Design Decisions and Trade-Offs

| Data Structure | Considered | Selected | Reason |
|----------------|------------|----------|--------|
| **DynamicArray** | Increase by 1.5×, Double Capacity | **Double Capacity** | Provides average **O(1)** append. |
| **LinkedList** | Doubly Linked List, Singly Linked List | **Singly Linked List** | Less memory consumption. |
| **HashMap** | Open Addressing, Separate Chaining | **Separate Chaining** | Easier deletion.<br>Simpler implementation. |


---
<br><br>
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
