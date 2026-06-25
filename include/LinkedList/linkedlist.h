#pragma once
#include <iostream>
#include <stdexcept>
#include "../utils/ErrorHandler.h" // ErrorHandler file is called

template <typename T>
class LinkedList
{
private:
    struct Node
    {
        T value;
        Node *next;

        Node(const T &val) : value(val), next(nullptr) {}
    };

    Node *head;
    Node *tail;
    int currentSize;

    void destroyAll()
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

    Node *getNode(int index) const // return complete node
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

public:
    // Constructor
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        currentSize = 0;
    }

    // Destructor
    ~LinkedList()
    {
        destroyAll();
    }

    // Copy Constructor
    LinkedList(const LinkedList &other)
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

    // Copy Assignment
    LinkedList &operator=(const LinkedList &other)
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

    // Insert Front (O(1))
    void insertFront(const T &value)
    {
        Node *node = new Node(value);

        node->next = head;
        head = node;

        if (tail == nullptr)
            tail = node;

        currentSize++;
    }

    // Insert Back 
    void insertBack(const T &value)
    {
        Node *node = new Node(value);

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

    // insert at a particular poition
    void insert(int index, const T &value)
    {
        if (index < 0 || index > currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            return;
        }

        // insert at Beginning
        if (index == 0)
        {
            insertFront(value);
            return;
        }

        // insert at End
        if (index == currentSize)
        {
            insertBack(value);
            return;
        }

        // Middle
        Node *prev = getNode(index - 1);
        Node *node = new Node(value);
        node->next = prev->next;
        prev->next = node;
        currentSize++;
    }

    // Remove element at index
    void remove(int index)
    {
        if (index < 0 || index >= currentSize)
        {
            ErrorHandler::invalidIndex(index, currentSize);
            return;
        }
        Node *toDelete = nullptr;
        if (index == 0)
        {
            toDelete = head;
            head = head->next;
            if (head == nullptr)
                tail = nullptr;
        }
        else
        {
            Node *prev = getNode(index - 1);
            toDelete = prev->next;
            prev->next = toDelete->next;

            if (toDelete == tail)
                tail = prev;
        }

        delete toDelete;
        currentSize--;
    }

    // Get (non-const)
    T &get(int index)
    { // return the node value
        return getNode(index)->value;
    }

    // Get (const)
    const T &get(int index) const
    {
        return getNode(index)->value;
    }

    // Display list
    void display() const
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

    // Size
    int size() const
    {
        return currentSize;
    }

    // delete all elements 
    void clear()
    {
        destroyAll();
    }

    // Empty check
    bool isEmpty() const
    {
        return currentSize == 0;
    }
};