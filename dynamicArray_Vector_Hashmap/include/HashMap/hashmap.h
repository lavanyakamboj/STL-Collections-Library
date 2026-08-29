#pragma once

#include <iostream>
#include <string>
#include <cstring>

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
        Entry(const KeyType &k, const ValueType &v);

        bool operator==(const Entry &other) const;
    };

    DynamicArray<LinkedList<Entry>> buckets;
    int bucketCount;
    int currentSize;

    float loadFactor() const;
    void resize();

    size_t hashFunction(int key) const;
    size_t hashFunction(char key) const;
    size_t hashFunction(float key) const;
    size_t hashFunction(double key) const;
    size_t hashFunction(long long key) const;
    size_t hashFunction(const std::string &key) const;

    template <typename T>
    size_t hashFunction(const T &key) const;

    size_t getBucketIndex(const KeyType &key) const;

public:
    HashMap();
    HashMap(const HashMap &other);
    HashMap &operator=(const HashMap &other);
    ~HashMap();

    int size() const;
    bool isEmpty() const;

    void insert(const KeyType &key, const ValueType &value);
    bool containsKey(const KeyType &key) const;
    ValueType *get(const KeyType &key);
    void remove(const KeyType &key);
    void clear();
    void display() const;
};

#include "../../src/HashMap/HashMap.tpp"