#include <iostream>
#include "DynamicArray.h"

int main() {
    DynamicArray<std::string> arr;

    arr.append("D");
    arr.append("E");
    arr.display();
    return 0;
}