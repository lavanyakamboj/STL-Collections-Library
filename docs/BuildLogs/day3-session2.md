# Session 2 — Separating Template Classes into Header and TPP Files

**Date:** June 25  
**Duration:** 40 minutes

---

## Goal

Separate all template classes into different files to make the project cleaner and easier to understand.

The classes were:

- `DynamicArray`
- `LinkedList`
- `HashMap`

For each class, I created:

- `.h` file for class declaration
- `.tpp` file for function implementations

---

## Problem Encountered

Earlier, all the code of each class was written inside one `.h` file.

The code was working, but the files became very long and difficult to read.

I separate the implementation into another file.

While doing this, I learned that template classes are different from normal classes. Their functions are written in a different way.

After separating the files, VS Code also showed this error:

```text
HashMap is not a template
```

But the project was still compiling and running correctly.

---

## What I Tried

First, I moved all class declarations and function prototypes into the `.h` files.

For example:

```cpp
template <typename T>
class DynamicArray
{
public:
    DynamicArray();

    void append(const T& value);
    void remove(int index);
    int size() const;
};
```

Then I moved all function definitions into the `.tpp` files.

Example:

```cpp
template <typename T>
DynamicArray<T>::DynamicArray()
{
    currentSize = 0;
    currentCapacity = 4;
}
```

I did the same for `LinkedList` and `HashMap`.

---

## Project Structure

After separating the files, my project looked like this:

```text
include/
│
├── DynamicArray/
│   └── DynamicArray.h
│
├── LinkedList/
│   └── LinkedList.h
│
└── HashMap/
    └── HashMap.h

src/
│
├── DynamicArray/
│   └── DynamicArray.tpp
│
├── LinkedList/
│   └── LinkedList.tpp
│
└── HashMap/
    └── hashmap.tpp
```

At the end of every header file, I included its `.tpp` file.

Example:

```cpp
#include "../../src/DynamicArray/DynamicArray.tpp"
```

```cpp
#include "../../src/LinkedList/LinkedList.tpp"
```

```cpp
#include "../../src/HashMap/hashmap.tpp"
```
---

## Outcome

Now all three template classes are separated properly.

- `DynamicArray`
- `LinkedList`
- `HashMap`

Each class now has:

- `.h` file for declarations
- `.tpp` file for implementations

The project is now cleaner, easier to read, and easier to manage than before.