#pragma once
#include <iostream>
#include <string>
#include "../DynamicArray/DynamicArray.h"
#include "../LinkedList/linkedlist.h"

template <typename KeyType, typename ValueType>
class HashMap
{
private:
    struct Entry
    {
        KeyType key;
        ValueType value;

        Entry() {}

        Entry(const KeyType &k, const ValueType &v)
        {
            key = k;
            value = v;
        }

        bool operator==(const Entry &other) const
        {
            return key == other.key;
        }
    };

    DynamicArray<LinkedList<Entry>> buckets;
    int bucketCount;
    int currentSize;

    // hash for int
    size_t hashFunction(int key) const
    {
        return static_cast<size_t>(key);
    }

    // hash for char
    size_t hashFunction(char key) const
    {
        return static_cast<size_t>(static_cast<unsigned char>(key));
    }

    // hash for string
    size_t hashFunction(const std::string &key) const
    {
        size_t hash = 0;
        for (char c : key)
        {
            hash = hash * 31 + static_cast<unsigned char>(c);
        }
        return hash;
    }

    // final bucket index (IMPORTANT: modulo here)
    size_t getBucketIndex(const KeyType &key) const
    {
        return hashFunction(key) % bucketCount;
    }
    

public:
    // constructor
    HashMap(int bucketsSize = 8)
    {
        bucketCount = bucketsSize;
        currentSize = 0;

        for (int i = 0; i < bucketCount; i++)
        {
            buckets.append(LinkedList<Entry>());
        }
    }

    int size() const
    {
        return currentSize;
    }

    bool isEmpty() const
    {
        return currentSize == 0;
    }
};