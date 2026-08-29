# Session 3 : HashMap Updates

## Date: June 25

**Duration:** 60 minutes

---

## Goal

Implement the copy constructor, assignment operator, and destructor for `HashMap`. Update the `DynamicArray` destructor handling and modify the design proposal according to the final implementation.

---

## Problem Encountered

The `HashMap` was missing the copy constructor, assignment operator, and destructor.

In `DynamicArray`, the destructor was being called for every data type.

```cpp
for (int i = 0; i < currentSize; i++)
{
    data[i].~T();
}
```

This is not required for primitive data types like `int`.

---

## What I Tried

* Updated `destroyElements()` to call the destructor only for non-trivial data types.

```cpp
if constexpr (!std::is_trivially_destructible_v<T>)
{
    for (int i = 0; i < currentSize; i++)
    {
        data[i].~T();
    }
}
```

This checks whether the data type needs a destructor. If `T` is a class type like `std::string`, the destructor is called for every element. If `T` is a primitive type like `int`, this block is skipped.

* Implemented the copy constructor in `HashMap`.
* Implemented the assignment operator in `HashMap`.
* Implemented the destructor in `HashMap`.
* Updated the design proposal by adding the new functions required during implementation.

---

## Outcome

* `HashMap` now supports proper copying and cleanup.
* `DynamicArray` calls the destructor only for data types that need it.
* Unnecessary destructor calls for primitive data types are avoided.
* The design proposal is updated according to the final implementation.
