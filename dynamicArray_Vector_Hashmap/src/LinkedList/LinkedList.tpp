// Node constructor

template <typename T>
LinkedList<T>::Node::Node(const T &val)
    : value(val), next(nullptr)
{
}

// Default constructor
// Creates an empty node for linked list.
template <typename T>
LinkedList<T>::LinkedList()
{
    head = nullptr;
    tail = nullptr;
    currentSize = 0;
}

// Destructor
// Frees all allocated nodes before the object is destroyed.
template <typename T>
LinkedList<T>::~LinkedList()
{
    destroyAll();
}

//destroyAll
// Deletes every node in the list
template <typename T>
void LinkedList<T>::destroyAll()
{
    Node *curr = head;

    while (curr)
    {
        Node *nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }

    head = nullptr;
    tail = nullptr;
    currentSize = 0;
}

// getNode
// Returns the node at the given index.
template <typename T>
typename LinkedList<T>::Node *LinkedList<T>::getNode(int index) const
{
    if (index < 0 || index >= currentSize)
    {
        throw std::out_of_range("Index out of range");
    }

    Node *curr = head;

    for (int i = 0; i < index; i++)
    {
        curr = curr->next;
    }

    return curr;
}

// Copy constructor
// Creates a deep copy of another linked list.
template <typename T>
LinkedList<T>::LinkedList(const LinkedList &other)
{
    head = nullptr;
    tail = nullptr;
    currentSize = 0;

    Node *curr = other.head;

    while (curr)
    {
        insertBack(curr->value);
        curr = curr->next;
    }
}

// Copy assignment operator
// Replaces the current list with a deep copy of another list.
template <typename T>
LinkedList<T> &LinkedList<T>::operator=(const LinkedList &other)
{
    if (this == &other)
        return *this;

    destroyAll();

    Node *curr = other.head;

    while (curr)
    {
        insertBack(curr->value);
        curr = curr->next;
    }

    return *this;
}

//insertFront
// Inserts a new node at the beginning of the list.
template <typename T>
void LinkedList<T>::insertFront(const T &value)
{
    Node *node = new Node(value);

    node->next = head;
    head = node;

    // If the list was empty,
    // both head and tail point to the new node.
    if (tail == nullptr)
        tail = node;

    currentSize++;
}

// insertBack
// Inserts a new node at the end of the list.
template <typename T>
void LinkedList<T>::insertBack(const T &value)
{
    Node *node = new Node(value);

    // If the list is empty,
    // the new node becomes both head and tail.
    if (tail == nullptr)
    {
        head = tail = node;
    }
    else
    {
        tail->next = node;
        tail = node;
    }

    currentSize++;
}

// insert
// Inserts a value at the specified index.
template <typename T>
void LinkedList<T>::insert(int index, const T &value)
{
    // Check for invalid index.
    if (index < 0 || index > currentSize)
    {
        ErrorHandler::invalidIndex(index, currentSize);
        return;
    }

    // Insert at the beginning.
    if (index == 0)
    {
        insertFront(value);
        return;
    }

    // Insert at the end.
    if (index == currentSize)
    {
        insertBack(value);
        return;
    }

    // Insert between two existing nodes.
    Node *prev = getNode(index - 1);
    Node *node = new Node(value);

    node->next = prev->next;
    prev->next = node;

    currentSize++;
}

//remove
// Removes the node at the given index.
template <typename T>
void LinkedList<T>::remove(int index)
{
    // Check for invalid index.
    if (index < 0 || index >= currentSize)
    {
        ErrorHandler::invalidIndex(index, currentSize);
        return;
    }

    Node *toDelete = nullptr;

    // Remove the first node.
    if (index == 0)
    {
        toDelete = head;
        head = head->next;

        // If the list becomes empty,
        // update the tail as well.
        if (head == nullptr)
            tail = nullptr;
    }
    else
    {
        Node *prev = getNode(index - 1);
        toDelete = prev->next;
        prev->next = toDelete->next;

        // If the last node is removed,
        // update the tail pointer.
        if (toDelete == tail)
            tail = prev;
    }

    delete toDelete;
    currentSize--;
}

// get
// Returns a reference to the value at the given index.
template <typename T>
T &LinkedList<T>::get(int index)
{
    return getNode(index)->value;
}

// Const get().
template <typename T>
const T &LinkedList<T>::get(int index) const
{
    return getNode(index)->value;
}

//display
// Displays all elements in the linked list.
template <typename T>
void LinkedList<T>::display() const
{
    Node *curr = head;

    while (curr)
    {
        std::cout << curr->value;

        if (curr->next)
            std::cout << " -> ";

        curr = curr->next;
    }

    std::cout << " -> null\n";
}

//size
// Returns the number of elements in the list.
template <typename T>
int LinkedList<T>::size() const
{
    return currentSize;
}

// clear
// Removes all elements from the list.
template <typename T>
void LinkedList<T>::clear()
{
    destroyAll();
}

// isEmpty
// Returns true if the list is empty,
template <typename T>
bool LinkedList<T>::isEmpty() const
{
    return currentSize == 0;
}