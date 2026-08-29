# Daily Design Journal · Day 3

---

# Section 1 — Specific Bug

### Bug 1

While separating my template classes into `.h` and `.tpp` files, VS Code showed this error:

```text
HashMap is not a template
```

But the project compiled and ran correctly.

### Bug 2

In `DynamicArray`, I was calling the destructor for every data type.

```cpp
for (int i = 0; i < currentSize; i++)
{
    data[i].~T();
}
```

This is not required for primitive data types like `int`.

---

# Section 2 — Failed Attempt

At first, my `HashMap` only inserted elements into the buckets. After adding more elements, collisions started increasing because the bucket size never changed.

Then I added `loadFactor()` and checked it after every insertion.

```cpp
if (loadFactor() >= 0.75f)
{
    resize();
}
```

After that, I wrote the `resize()` function which creates new buckets and reinserts all the old elements.

I also separated all the template classes into `.h` and `.tpp` files. At first I thought I had done something wrong because VS Code showed **"HashMap is not a template"**, but after compiling I found that the project was working correctly.

In `DynamicArray`, I was calling the destructor for every element.

```cpp
for (int i = 0; i < currentSize; i++)
{
    data[i].~T();
}
```

Then I changed it to:

```cpp
if constexpr (!std::is_trivially_destructible_v<T>)
{
    for (int i = 0; i < currentSize; i++)
    {
        data[i].~T();
    }
}
```

Now the destructor is only called for data types that actually need it.

I also implemented the copy constructor, assignment operator, and destructor in `HashMap` and updated the design proposal with the new functions.

---

# Section 3 — Learning Reflection

Today I learned how rehashing works in a `HashMap`. Earlier I was only inserting elements, but now I understand why resizing and rehashing are needed when the load factor increases.

I also learned how to separate template classes into `.h` and `.tpp` files, which makes the project cleaner.

Another thing I learned is that destructors should not be called for primitive data types. Using `if constexpr` helped me handle different data types correctly.
