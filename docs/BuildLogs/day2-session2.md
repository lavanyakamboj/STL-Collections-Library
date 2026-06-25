# Session 2 : Linked List Concept + Dynamic Array Remove Bug Fix

**Date:** June 24  
**Duration:** ~50 minutes  

## Goal

Understand how insertion works in a linked list (at a particular index) and fix a bug in Dynamic Array remove() function.

## Problem Encountered
In Linked List, I did not actually write the insert function for a particular index, but I tried to understand how insertion at a specific index works and then implemented that logic.  
In Dynamic Array remove(), there was a bug where destructor was being called in the wrong way and causing issues during shifting of elements.

## What I Tried
I understood the idea of moving through the linked list step by step to reach the correct index and how nodes connect with pointers. (No full function implemented)

In Dynamic Array, I checked this buggy code:

data[i].~T();                  
new (&data[i]) T(data[i + 1]); 
data[i].~T();

I realized destructor was being called twice, which was wrong.

I fixed it by removing the extra destructor call:

data[i].~T();                  
new (&data[i]) T(data[i + 1]); 

## Outcome
Understood the idea of insertion  in middle in a linked list  (how traversal and linking works).  
Fixed a problem in Dynamic Array remove() where destructor was being called multiple times.  
Learned that in placement new operations, destructor should not be called extra times or it breaks memory handling.
