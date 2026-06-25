# Session 1 — HashMap Rehashing and Generic Hash Functions

**Date:** June 25
**Duration:** 90 minutes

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
