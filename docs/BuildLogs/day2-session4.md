
# Session 4 — HashMap Core Functions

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