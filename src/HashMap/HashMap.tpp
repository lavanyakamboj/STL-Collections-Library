#pragma once

template <typename KeyType, typename ValueType>
HashMap<KeyType, ValueType>::Entry::Entry(const KeyType &k, const ValueType &v)
{
    key = k;
    value = v;
}

template <typename KeyType, typename ValueType>
bool HashMap<KeyType, ValueType>::Entry::operator==(const Entry &other) const
{
    return key == other.key;
}

template <typename KeyType, typename ValueType>
float HashMap<KeyType, ValueType>::loadFactor() const
{
    return static_cast<float>(currentSize) / bucketCount;
}

template <typename KeyType, typename ValueType>
void HashMap<KeyType, ValueType>::resize()
{
    int oldBucketCount = bucketCount;

    DynamicArray<LinkedList<Entry>> oldBuckets = buckets;

    bucketCount = bucketCount * 2;

    buckets.clear();

    for (int i = 0; i < bucketCount; i++)
    {
        buckets.append(LinkedList<Entry>());
    }

    currentSize = 0;

    for (int i = 0; i < oldBucketCount; i++)
    {
        LinkedList<Entry> &bucket = oldBuckets.getRef(i);

        for (int j = 0; j < bucket.size(); j++)
        {
            insert(bucket.get(j).key, bucket.get(j).value);
        }
    }
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(int key) const
{
    return static_cast<size_t>(key < 0 ? -key : key);
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(char key) const
{
    return static_cast<size_t>(static_cast<unsigned char>(key));
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(float key) const
{
    unsigned int bits;
    std::memcpy(&bits, &key, sizeof(float));
    return static_cast<size_t>(bits);
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(double key) const
{
    unsigned long long bits;
    std::memcpy(&bits, &key, sizeof(double));
    return static_cast<size_t>(bits);
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(long long key) const
{
    return static_cast<size_t>(key < 0 ? -key : key);
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(const std::string &key) const
{
    size_t hash = 0;

    for (char c : key)
    {
        hash = hash * 31 + static_cast<unsigned char>(c);
    }

    return hash;
}

template <typename KeyType, typename ValueType>
template <typename T>
size_t HashMap<KeyType, ValueType>::hashFunction(const T &key) const
{
    const unsigned char *bytes =
        reinterpret_cast<const unsigned char *>(&key);

    size_t hash = 0;

    for (size_t i = 0; i < sizeof(T); i++)
    {
        hash = hash * 31 + bytes[i];
    }

    return hash;
}

template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::getBucketIndex(const KeyType &key) const
{
    return hashFunction(key) % bucketCount;
}

template <typename KeyType, typename ValueType>
HashMap<KeyType, ValueType>::HashMap()
{
    bucketCount = 8;
    currentSize = 0;

    for (int i = 0; i < bucketCount; i++)
    {
        buckets.append(LinkedList<Entry>());
    }
}

template <typename KeyType, typename ValueType>
int HashMap<KeyType, ValueType>::size() const
{
    return currentSize;
}

template <typename KeyType, typename ValueType>
bool HashMap<KeyType, ValueType>::isEmpty() const
{
    return currentSize == 0;
}

template <typename KeyType, typename ValueType>
void HashMap<KeyType, ValueType>::insert(const KeyType &key, const ValueType &value)
{
    int bucketIndex = static_cast<int>(getBucketIndex(key));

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

    if (loadFactor() >= 0.75f)
    {
        resize();
    }
}

template <typename KeyType, typename ValueType>
bool HashMap<KeyType, ValueType>::containsKey(const KeyType &key) const
{
    int bucketIndex = static_cast<int>(getBucketIndex(key));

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

template <typename KeyType, typename ValueType>
ValueType *HashMap<KeyType, ValueType>::get(const KeyType &key)
{
    int bucketIndex = static_cast<int>(getBucketIndex(key));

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

template <typename KeyType, typename ValueType>
void HashMap<KeyType, ValueType>::remove(const KeyType &key)
{
    int bucketIndex = static_cast<int>(getBucketIndex(key));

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

template <typename KeyType, typename ValueType>
void HashMap<KeyType, ValueType>::clear()
{
    for (int i = 0; i < bucketCount; i++)
    {
        buckets.getRef(i).clear();
    }

    currentSize = 0;
}

template <typename KeyType, typename ValueType>
void HashMap<KeyType, ValueType>::display() const
{
    for (int i = 0; i < bucketCount; i++)
    {
        std::cout << "Bucket " << i << ": ";

        const LinkedList<Entry> &bucket = buckets.getRef(i);

        for (int j = 0; j < bucket.size(); j++)
        {
            std::cout << "("
                      << bucket.get(j).key
                      << ", "
                      << bucket.get(j).value
                      << ") ";
        }

        std::cout << '\n';
    }
}