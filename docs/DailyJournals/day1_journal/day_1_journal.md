**Date:** June 23

---

# Section 1 — Specific Bug

### Bug 1

I tried to use `malloc()` with `std::string`.

```cpp
std::string* arr = (std::string*)malloc(sizeof(std::string));
```

The program will not work properly because `malloc()` only allocates memory. It does not call the constructor.

---

### Bug 2

While making `insertBack()` in Linked List, the program crashed when I inserted the first node.

```cpp
Node* curr = head;

while(curr->next != nullptr)
{
    curr = curr->next;
}
```

**Runtime Output**

```
Segmentation Fault
```

The problem was that `head` was `nullptr`, but I was trying to access `curr->next`.

---

# Section 2 — Failed Attempt

At first, I thought `malloc()` works like `new` and creates the object automatically. Later I learned that it only allocates memory.

In the linked list, I forgot to check if the list was empty before traversing it. Because of this, the program crashed on the first insertion.

After understanding the problem, I used Placement New for `std::string` and added an `if(head == nullptr)` check in `insertBack()`.

---

# Section 3 — Learning Reflection

Today I learned that allocating memory and creating an object are not the same thing. `malloc()` only gives memory, but it does not call the constructor. For class objects like `std::string`, I have to use Placement New.

I also learned that I should always handle special cases. My `insertBack()` function crashed because I did not check if the list was empty. After adding that check, it worked correctly.

Overall, today I understood basic memory management and how to safely insert nodes into a linked list.
