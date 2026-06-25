#pragma once

#include <iostream>
#include <cstdlib>
#include <stdexcept>

template<typename T>
class DynamicArray {
private:
    T* data;
    int currentSize;
    int currentCapacity;

    void resize(){
        if(currentCapacity <= 0){
            throw std::runtime_error("Invalid capacity");
        }
        int newCapacity = currentCapacity * 2;
        T* newData = (T*)malloc(sizeof(T) * newCapacity);
        if(newData == nullptr){
            throw std::runtime_error("Memory allocation failed in resize");
        }
        for(int i = 0; i < currentSize; i++){
            newData[i] = data[i];
        }
        free(data);
        data = newData;
        currentCapacity = newCapacity;
    }

public:
    DynamicArray(){
        currentSize = 0;
        currentCapacity = 4;
        data = (T*)calloc(currentCapacity, sizeof(T));
        if(data == nullptr){
            throw std::runtime_error("Memory allocation failed in constructor");
        }
    }

    ~DynamicArray(){
        free(data);
        data = nullptr;
    }

    void append(const T& value){
        if(data == nullptr){
            throw std::runtime_error("Array not initialized");
        }
        if(currentSize == currentCapacity){
            resize();
        }
        data[currentSize++] = value;
    }

    void insert(int index, const T& value){
        if(index < 0 || index > currentSize){
            throw std::out_of_range("Invalid index");
        }
        if(currentSize == currentCapacity){
            resize();
        }
        for(int i = currentSize; i > index; i--){
            data[i] = data[i - 1];
        }
        data[index] = value;
        currentSize++;
    }

    void remove(int index){
        if(currentSize == 0){
            throw std::runtime_error("Container empty");
        }
        if(index < 0 || index >= currentSize){
            throw std::out_of_range("Invalid index");
        }
        for(int i = index; i < currentSize - 1; i++){
            data[i] = data[i + 1];
        }
        currentSize--;
    }

    T get(int index) const{
        if (index < 0 || index >= currentSize){
            throw std::out_of_range("Invalid index");
        }
        return data[index];
    }

    int size() const{
        return currentSize;
    }

    int capacity() const{
        return currentCapacity;
    }

    bool isEmpty() const{
        return currentSize == 0;
    }
};