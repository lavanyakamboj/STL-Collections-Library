#include <iostream>
#include <string>
#include "DynamicArray.h"

int main() {
DynamicArray<int> a;
a.append(1);
DynamicArray<int> b = a; // shallow copy — both point to same data
// ~b() calls free(data) — ~a() calls free on already-freed ptr → crash
     
}