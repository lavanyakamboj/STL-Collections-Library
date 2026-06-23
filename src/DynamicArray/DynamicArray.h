#pragma once
#include <iostream>
#include "../utils/ErrorHandler.h"

template <typename T>
class DynamicArray{
private:
    T* data;
    int currentSize;
    int currentCapacity;
    void resize(){
        int newCapacity = currentCapacity * 2;
        T* newData = (T*)malloc(sizeof(T) * newCapacity);
        if (!newData){
            ErrorHandler::allocationFailed("resize");
            return;
        }
        for (int i = 0; i < currentSize; i++){
            newData[i] = data[i];
        }
        free(data);
        data = newData;
        currentCapacity = newCapacity;
    }

public:
    DynamicArray() {
        currentSize = 0;
        currentCapacity = 4;
        data = (T*)malloc(sizeof(T) * currentCapacity);
        if (!data) {
            ErrorHandler::allocationFailed("constructor");
        }
    }

    ~DynamicArray() {
        free(data);
    }

    void append(const T& value) {
        if (currentSize == currentCapacity) {
            resize();
        }
        data[currentSize] = value;
        currentSize++;
    }

    void display() const {
        for (int i = 0; i < currentSize; i++) {
            std::cout << data[i] << " ";
        }
    }
};