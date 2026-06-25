#include "DynamicArray.h"
#include <iostream>
#include <cassert>

int main()
{
    DynamicArray<int> arr;

    std::cout << "Testing append...\n";
    arr.append(10);
    arr.append(20);
    arr.append(30);
    arr.display();
    assert(arr.size() == 3);

    std::cout << "Testing insert...\n";
    arr.insert(1, 15);   // 10 15 20 30
    arr.display();
    assert(arr.get(1) == 15);

    std::cout << "Testing set...\n";
    arr.set(2, 99);      // 10 15 99 30
    arr.display();
    assert(arr.get(2) == 99);

    std::cout << "Testing remove...\n";
    arr.remove(1);       // remove 15 → 10 99 30
    arr.display();
    assert(arr.size() == 3);
    assert(arr.get(1) == 99);

    std::cout << "Testing capacity growth...\n";
    int oldCap = arr.capacity();
    for (int i = 0; i < 10; i++)
    {
        arr.append(i);
    }
    arr.display();
    assert(arr.capacity() >= oldCap);

    std::cout << "Testing copy constructor...\n";
    DynamicArray<int> arr2 = arr;
    arr2.display();
    assert(arr2.size() == arr.size());
    assert(arr2.get(0) == arr.get(0));

    std::cout << "Testing assignment operator...\n";
    DynamicArray<int> arr3;
    arr3.append(100);
    arr3.append(200);

    arr3 = arr;
    arr3.display();
    assert(arr3.size() == arr.size());

    std::cout << "Testing clear...\n";
    arr.clear();
    assert(arr.empty() == true);
    arr.display();

    std::cout << "Testing get boundary...\n";
    arr.get(100); // should trigger error handler safely

    std::cout << "\nAll tests passed successfully!\n";

    return 0;
}