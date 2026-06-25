# Session 1 : Linked List  
## Date: June 24  
**Duration:**  60 minutes  

---

## Goal  
Add `tail pointer`, `remove()`, `get()`, `copy constructor` and `copy assignment` to the linked list.

---

## Problems Encountered  

### Problem 1 — `insertBack()` was slow  
Earlier I was going through the whole list every time to reach the last node.  
I added a **tail pointer** so now it directly points to the last node and insertBack() works without looping.

---

### Problem 2 — destroyAll() issue  
After deleting the list, tail was not set to nullptr.  
So even after cleanup, tail was pointing to invalid memory.

---

## What I Tried  

- Added tail pointer and updated it in insert and remove functions  
- Made sure tail is updated when last node is removed  
- Wrote getNode() helper to avoid repeating traversal code   

---

## Outcome  

- insertBack() is now fast (no loop, O(1))  
- remove() works correctly in all cases  
- get() works properly and returns reference    
- No memory issues and destructor cleans everything properly 