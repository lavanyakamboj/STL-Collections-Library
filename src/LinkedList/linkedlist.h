#pragma once
#include <iostream>

template <typename T>
class LinkedList {
private:

    struct Node {
        T value;
        Node* next;

        Node(const T& val) {
            value = val;
            next = nullptr;
        }
    };

    Node* head;
    int currentSize;

    void destroyAll() {
        Node* curr = head;

        while (curr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }

        head = nullptr;
        currentSize = 0;
    }

public:

    LinkedList() {
        head = nullptr;
        currentSize = 0;
    }

    ~LinkedList() {
        destroyAll();
    }

    void insertFront(const T& value) {
        Node* node = new Node(value);

        node->next = head;
        head = node;

        currentSize++;
    }

    void insertBack(const T& value) {
        Node* node = new Node(value);

        if (!head) {
            head = node;
        } else {
            Node* curr = head;

            while (curr->next != nullptr) {
                curr = curr->next;
            }

            curr->next = node;
        }

        currentSize++;
    }

    void display() const {
        Node* curr = head;

        while (curr) {
            std::cout << curr->value;

            if (curr->next)
                std::cout << " -> ";

            curr = curr->next;
        }

        std::cout << " -> null\n";
    }

    int size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }
};