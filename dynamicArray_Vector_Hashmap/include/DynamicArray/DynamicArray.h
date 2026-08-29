#pragma once

#include <iostream>
#include <cstdlib>
#include <new>
#include <type_traits>
#include "../utils/ErrorHandler.h"

template <typename T>
class DynamicArray
{
private:
    T *data;
    int currentSize;
    int currentCapacity;

    void destroyElements();
    bool resize();

public:
    DynamicArray();
    DynamicArray(int capacity);
    DynamicArray(const DynamicArray &other);

    DynamicArray &operator=(const DynamicArray &other);

    ~DynamicArray();

    void append(const T &value);
    void insert(int index, const T &value);
    void remove(int index);

    T get(int index) const;

    int size() const;
    int capacity() const;

    void clear();
    bool empty() const;

    void set(int index, const T &value);
    void display() const;

    const T &getRef(int index) const;
    T &getRef(int index);
};

#include "../../src/DynamicArray/DynamicArray.tpp"