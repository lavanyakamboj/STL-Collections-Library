#pragma once

// Entry constructor
template <typename KeyType, typename ValueType>
HashMap<KeyType, ValueType>::Entry::Entry(const KeyType &k, const ValueType &v)
{
    key = k;
    value = v;
}

// Compare two entries
template <typename KeyType, typename ValueType>
bool HashMap<KeyType, ValueType>::Entry::operator==(const Entry &other) const
{
    return key == other.key;
}

// Calculate load factor
template <typename KeyType, typename ValueType>
float HashMap<KeyType, ValueType>::loadFactor() const
{
    return static_cast<float>(currentSize) / bucketCount;
}

// Resize and rehash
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

// Hash function for int
template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(int key) const
{
    unsigned int hash = static_cast<unsigned int>(key);
    hash ^= (hash >> 16);
    return static_cast<size_t>(hash);
}

// Hash function for char
template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(char key) const
{
    return static_cast<size_t>(static_cast<unsigned char>(key));
}

// Hash function for float
template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(float key) const
{
    unsigned int bits;
    std::memcpy(&bits, &key, sizeof(float));
    return static_cast<size_t>(bits);
}

// Hash function for double
template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(double key) const
{
    unsigned long long bits;
    std::memcpy(&bits, &key, sizeof(double));
    return static_cast<size_t>(bits);
}

// Hash function for long long
template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::hashFunction(long long key) const
{
    return static_cast<size_t>(key < 0 ? -key : key);
}

// Hash function for string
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

// Generic hash function
template <typename KeyType, typename ValueType>
template <typename T>
size_t HashMap<KeyType, ValueType>::hashFunction(const T &key) const
{
    if constexpr (requires { key.hash(); })
    {
        return hashFunction(key.hash());
    }
    else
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
}

// Get bucket index
template <typename KeyType, typename ValueType>
size_t HashMap<KeyType, ValueType>::getBucketIndex(const KeyType &key) const
{
    return hashFunction(key) % bucketCount;
}

// Constructor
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

// Copy constructor
template <typename KeyType, typename ValueType>
HashMap<KeyType, ValueType>::HashMap(const HashMap &other)
{
    bucketCount = other.bucketCount;
    currentSize = other.currentSize;
    buckets = other.buckets;
}

// Assignment operator
template <typename KeyType, typename ValueType>
HashMap<KeyType, ValueType> &
HashMap<KeyType, ValueType>::operator=(const HashMap &other)
{
    if (this != &other)
    {
        bucketCount = other.bucketCount;
        currentSize = other.currentSize;
        buckets = other.buckets;
    }

    return *this;
}

// Destructor
template <typename KeyType, typename ValueType>
HashMap<KeyType, ValueType>::~HashMap()
{
    clear();
}

// Get current size
template <typename KeyType, typename ValueType>
int HashMap<KeyType, ValueType>::size() const
{
    return currentSize;
}

// Check if empty
template <typename KeyType, typename ValueType>
bool HashMap<KeyType, ValueType>::isEmpty() const
{
    return currentSize == 0;
}

// Insert key-value pair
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

// Check if key exists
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

// Get value by key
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

// Remove key-value pair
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

// Clear all elements
template <typename KeyType, typename ValueType>
void HashMap<KeyType, ValueType>::clear()
{
    for (int i = 0; i < bucketCount; i++)
    {
        buckets.getRef(i).clear();
    }

    currentSize = 0;
}

// Display all elements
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