#pragma once

#include <iostream>
#include <cstdlib>                 // used for malloc, free
#include <new>                     // used for placement new
#include "../utils/ErrorHandler.h" // ErrorHandler file is called

template <typename T>
class DynamicArray
{
private:
    T *data;
    int currentSize;
    int currentCapacity;

    void destroyElements()
    {
        for (int i = 0; i < currentSize; i++)
        {
            data[i].~T();
        }
    }

    // resize logic -- Double the capacity
    bool resize()
    {
        int newCapacity = currentCapacity * 2;
        T *newData = static_cast<T *>(malloc(sizeof(T) * newCapacity));
        if (!newData)
        { // if memory allocation failed then newData have null --
            ErrorHandler::allocationFailed("resize");
            return false;
        }
        for (int i = 0; i < currentSize; i++)
        {
            new (&newData[i]) T(data[i]);
        }
        destroyElements();
        free(data);
        data = newData;
        currentCapacity = newCapacity;
        return true;
    }

public:
    // default constructor
    DynamicArray()
    {
        currentSize = 0;
        currentCapacity = 4;
        data = static_cast<T *>(malloc(sizeof(T) * currentCapacity));
        if (data == nullptr)
        {
            ErrorHandler::allocationFailed("constructor");
            currentCapacity = 0; // to avoide any garbage value
        }
    }
    // parameterised constructor
    DynamicArray(int capacity)
    {
        currentSize = 0;
        currentCapacity = capacity;

        data = static_cast<T *>(malloc(sizeof(T) * currentCapacity));

        if (data == nullptr)
        {
            ErrorHandler::allocationFailed("constructor");
            currentCapacity = 0;
        }
    }
    // Copy Constructor
    DynamicArray(const DynamicArray &other)
    {
        currentSize = other.currentSize;
        currentCapacity = other.currentCapacity;
        data = static_cast<T *>(malloc(sizeof(T) * currentCapacity));
        if (data == nullptr)
        {
            ErrorHandler::allocationFailed("copy constructor");
            currentSize = 0;
            currentCapacity = 0;
            return;
        }
        for (int i = 0; i < currentSize; i++)
        {
            new (&data[i]) T(other.data[i]);
        }
    }

    // Copy Assignment Operator
    DynamicArray &operator=(const DynamicArray &other)
    {
        if (this == &other)
        { // checking if both are same objects
            return *this;
        }
        T *newData = (T *)malloc(sizeof(T) * other.currentCapacity);
        if (newData == nullptr)
        {
            ErrorHandler::allocationFailed("assignment operator");
            return *this;
        }

        for (int i = 0; i < other.currentSize; i++)
        {
            new (&newData[i]) T(other.data[i]);
        }

        destroyElements();
        free(data);

        data = newData;
        currentSize = other.currentSize;
        currentCapacity = other.currentCapacity;
        return *this;
    }

    // Destructor
    ~DynamicArray()
    {
        destroyElements();
        free(data);
    }

    // Add element at end
    void append(const T &value)
    {
        if (currentSize == currentCapacity)
        {
            if (!resize())
            {
                return;
            }
        }

        new (&data[currentSize]) T(value);
        currentSize++;
    }

    // Insert at specific position
    void insert(int index, const T &value)
    {
        if (index < 0 || index > currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            return;
        }
        if (currentSize == currentCapacity)
        {
            if (!resize())
            {
                return;
            }
        }

        // Shift elements right
        for (int i = currentSize; i > index; i--)
        {
            new (&data[i]) T(data[i - 1]);
            data[i - 1].~T();
        }

        // Insert new value
        new (&data[index]) T(value);

        currentSize++;
    }

    void remove(int index)
    {
        if (index < 0 || index >= currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            return;
        }
        for (int i = index; i < currentSize - 1; i++)
        {
            data[i].~T();
            new (&data[i]) T(data[i + 1]);
        }

        data[currentSize - 1].~T();
        currentSize--;
    }

    // Get element
    T get(int index) const
    {
        if (index < 0 || index >= currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            return T{};
        }
        return data[index];
    }

    int size() const
    {
        return currentSize;
    }

    int capacity() const
    {
        return currentCapacity;
    }

    void clear()
    {
        destroyElements();
        currentSize = 0;
    }

    bool empty() const
    {
        return currentSize == 0; // comparision trur or false
    }

    void set(int index, const T &value)
    {
        if (index < 0 || index >= currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            return;
        }

        data[index] = value;
    }

    void display() const
    {
        for (int i = 0; i < currentSize; i++)
        {
            std::cout << data[i] << " ";
        }
        std::cout << '\n';
    }
    
    //  for hash map
    const T &getRef(int index) const
    {
        if (index < 0 || index >= currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            static T dummy{};
            return dummy;
        }

        return data[index];
    }

    T &getRef(int index)
    {
        if (index < 0 || index >= currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);

            static T dummy{};
            return dummy;
        }

        return data[index];
    }
};