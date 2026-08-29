# Session 3 — Hash Map Functions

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
