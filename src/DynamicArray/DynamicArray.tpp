template <typename T>

void DynamicArray<T>::destroyElements()
{
    for (int i = 0; i < currentSize; i++)
    {
        data[i].~T();
    }
}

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

template <typename T>
DynamicArray<T>::~DynamicArray()
{
    destroyElements();
    free(data);
}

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

template <typename T>
int DynamicArray<T>::size() const
{
    return currentSize;
}

template <typename T>
int DynamicArray<T>::capacity() const
{
    return currentCapacity;
}

template <typename T>
void DynamicArray<T>::clear()
{
    destroyElements();
    currentSize = 0;
}

template <typename T>
bool DynamicArray<T>::empty() const
{
    return currentSize == 0;
}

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

template <typename T>
void DynamicArray<T>::display() const
{
    for (int i = 0; i < currentSize; i++)
    {
        std::cout << data[i] << " ";
    }

    std::cout << '\n';
}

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