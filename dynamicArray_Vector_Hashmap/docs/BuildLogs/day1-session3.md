# Session 3 : Linked List 

## Date: June 23  
**Duration:** 45 minutes  

---

## Goal  
Implement `insertFront()`, `insertBack()`,`display()` for the singley linked list 

---

## Problem Encountered  
`insertBack()` crashed when the list was empty — I forgot to handle the case where `head` is `nullptr` before trying to traverse.

---

## What I Tried  

- Added an `if (!head)` check at the start of `insertBack()` to set `head = node` directly when the list is empty.  
- Used the `while (curr->next != nullptr)` loop to walk to the last node when the list is not empty.  
- Tested inserting one element first, then multiple elements using `insertBack()`.

---

## Outcome  
Both functions now work correctly.

- `insertFront()` adds elements in reverse order  
- `insertBack()` maintains insertion order  
- `currentSize` increments properly in both cases  