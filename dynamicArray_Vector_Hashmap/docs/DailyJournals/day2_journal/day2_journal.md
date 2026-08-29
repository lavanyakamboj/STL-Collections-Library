# Daily Design Journal — Day 2

**Date:** June 24

---

# Section 1 — Specific Bug

### Bug 1

While testing Linked List, I found that after deleting all nodes, `head` became `nullptr` but `tail` was still pointing to the last deleted node.

This was wrong because `tail` should also become `nullptr`.

**Fix**

```cpp
head = nullptr;
tail = nullptr;
currentSize = 0;
```

---

### Bug 2

In DynamicArray `remove()` function, I wrote:

```cpp
data[i].~T();
new (&data[i]) T(data[i + 1]);
data[i].~T();
```

I thought I should call the destructor again after placement new.

Later I understood that placement new already creates a new object in the same memory. Calling the destructor again is wrong and can cause undefined behaviour.

I removed the extra destructor call.

---

### Bug 3

While making HashMap, I first used `get()` to access a bucket.

The program compiled, but when I inserted data, HashMap was not changing.

Later I found that `get()` was returning a copy of the bucket.

I added `getRef()` so I could work on the original bucket.

---

# Section 2 — Failed Attempt

First I added the tail pointer, but I forgot to update it when the list became empty.

In DynamicArray, I thought calling the destructor again after placement new was correct, but later I understood that it was unnecessary.

In HashMap, I first used `get()` instead of `getRef()`. Because of that, all changes were happening on a copy, not on the actual bucket.

After changing it to `getRef()`, the HashMap started working correctly.

---

# Section 3 — Learning Reflection

Today I learned that small mistakes in pointers can create problems even if the program compiles.

I also learned that placement new should be used carefully because calling the destructor again can cause undefined behaviour.

The biggest thing I understood today was the difference between returning a copy and returning a reference. After using `getRef()`, I understood why HashMap was not updating before.
