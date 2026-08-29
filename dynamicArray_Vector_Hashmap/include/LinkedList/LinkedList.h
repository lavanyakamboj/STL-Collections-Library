#pragma once
#include <iostream>
#include <stdexcept>
#include "../utils/ErrorHandler.h"

template <typename T>
class LinkedList
{
private:
    struct Node
    {
        T value;
        Node *next;

        Node(const T &val); 
    };                      

    Node *head;
    Node *tail;
    int currentSize;

    void destroyAll();
    Node *getNode(int index) const;

public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList &other);
    LinkedList &operator=(const LinkedList &other);

    void insertFront(const T &value);
    void insertBack(const T &value);
    void insert(int index, const T &value);
    void remove(int index);

    T &get(int index);
    const T &get(int index) const;

    void display() const;
    int size() const;
    void clear();
    bool isEmpty() const;
};

#include "../../src/LinkedList/LinkedList.tpp"