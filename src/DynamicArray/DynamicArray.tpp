#include <type_traits>

// Destroy elements
template <typename T>
void DynamicArray<T>::destroyElements()
{
    if constexpr (!std::is_trivially_destructible_v<T>)
    {
        for (int i = 0; i < currentSize; i++)
        {
            data[i].~T();
        }
    }
}

// Resize array
template <typename T>
bool DynamicArray<T>::resize()
{
    int newCapacity = currentCapacity * 2;

    T *newData = static_cast<T *>(malloc(sizeof(T) * newCapacity));

    if (!newData)
    {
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

// Default constructor
template <typename T>
DynamicArray<T>::DynamicArray()
{
    currentSize = 0;
    currentCapacity = 4;

    data = static_cast<T *>(malloc(sizeof(T) * currentCapacity));

    if (data == nullptr)
    {
        ErrorHandler::allocationFailed("constructor");
        currentCapacity = 0;
    }
}

// Parameterized constructor
template <typename T>
DynamicArray<T>::DynamicArray(int capacity)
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

// Copy constructor
template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray &other)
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

// Assignment operator
template <typename T>
DynamicArray<T> &DynamicArray<T>::operator=(const DynamicArray &other)
{
    if (this == &other)
    {
        return *this;
    }

    T *newData = static_cast<T *>(malloc(sizeof(T) * other.currentCapacity));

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
template <typename T>
DynamicArray<T>::~DynamicArray()
{
    destroyElements();
    free(data);
}

// Append element
template <typename T>
void DynamicArray<T>::append(const T &value)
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

// Insert element
template <typename T>
void DynamicArray<T>::insert(int index, const T &value)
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

    for (int i = currentSize; i > index; i--)
    {
        new (&data[i]) T(data[i - 1]);
        data[i - 1].~T();
    }

    new (&data[index]) T(value);
    currentSize++;
}

// Remove element
template <typename T>
void DynamicArray<T>::remove(int index)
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
template <typename T>
T DynamicArray<T>::get(int index) const
{
    if (index < 0 || index >= currentSize)
    {
        ErrorHandler::invalidIndex(index, currentSize);
        return T{};
    }

    return data[index];
}

// Get size
template <typename T>
int DynamicArray<T>::size() const
{
    return currentSize;
}

// Get capacity
template <typename T>
int DynamicArray<T>::capacity() const
{
    return currentCapacity;
}

// Clear array
template <typename T>
void DynamicArray<T>::clear()
{
    destroyElements();
    currentSize = 0;
}

// Check if empty
template <typename T>
bool DynamicArray<T>::empty() const
{
    return currentSize == 0;
}

// Update element
template <typename T>
void DynamicArray<T>::set(int index, const T &value)
{
    if (index < 0 || index >= currentSize)
    {
        ErrorHandler::invalidIndex(index, currentSize);
        return;
    }

    data[index] = value;
}

// Display elements
template <typename T>
void DynamicArray<T>::display() const
{
    for (int i = 0; i < currentSize; i++)
    {
        std::cout << data[i] << " ";
    }

    std::cout << '\n';
}

// Get const reference
template <typename T>
const T &DynamicArray<T>::getRef(int index) const
{
    if (index < 0 || index >= currentSize)
    {
        ErrorHandler::invalidIndex(index, currentSize);
        static T dummy{};
        return dummy;
    }

    return data[index];
}

// Get reference
template <typename T>
T &DynamicArray<T>::getRef(int index)
{
    if (index < 0 || index >= currentSize)
    {
        ErrorHandler::invalidIndex(index, currentSize);
        static T dummy{};
        return dummy;
    }

    return data[index];
}