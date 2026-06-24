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
    HashMap()
    {
        bucketCount = 8;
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

    void insert(const KeyType &key, const ValueType &value)
    {
        int bucketIndex = getBucketIndex(key);

        LinkedList<Entry> &bucket = buckets.getRef(bucketIndex);
        for (int i = 0; i < bucket.size(); i++)
        {
            if (bucket.get(i).key == key)
            {
                bucket.get(i).value = value;
                return;
            }
        }
        bucket.insertBack(Entry(key, value));
        currentSize++;
    }

    bool containsKey(const KeyType &key) const
    {
        int bucketIndex = getBucketIndex(key);
        const LinkedList<Entry> &bucket = buckets.getRef(bucketIndex);
        for (int i = 0; i < bucket.size(); i++)
        {
            if (bucket.get(i).key == key)
            {
                return true;
            }
        }
        return false;
    }

    ValueType *get(const KeyType &key)
    {
        int bucketIndex = getBucketIndex(key);
        LinkedList<Entry> &bucket = buckets.getRef(bucketIndex);

        for (int i = 0; i < bucket.size(); i++)
        {
            if (bucket.get(i).key == key)
            {
                return &(bucket.get(i).value);
            }
        }

        return nullptr;
    }

    void remove(const KeyType &key)
    {
        int bucketIndex = getBucketIndex(key);

        LinkedList<Entry> &bucket = buckets.getRef(bucketIndex);

        for (int i = 0; i < bucket.size(); i++)
        {
            if (bucket.get(i).key == key)
            {
                bucket.remove(i);
                currentSize--;
                return;
            }
        }
    }

    void clear()
    {
        for (int i = 0; i < bucketCount; i++)
        {
            buckets.getRef(i).clear();
        }

        currentSize = 0;
    }

    void display() const
    {
        for (int i = 0; i < bucketCount; i++)
        {
            std::cout << "Bucket "
                      << i
                      << ": ";

            const LinkedList<Entry> &bucket =
                buckets.getRef(i);

            for (int j = 0; j < bucket.size(); j++)
            {
                std::cout
                    << "("
                    << bucket.get(j).key
                    << ", "
                    << bucket.get(j).value
                    << ") ";
            }

            std::cout << '\n';
        }
    }
};