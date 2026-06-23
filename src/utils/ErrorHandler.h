#pragma once
#include <iostream>
#include <string>

namespace ErrorHandler{
    inline void invalidIndex(int index, int size){
        std::cerr << "[Error] Invalid index: " << index << "  (valid range: 0 to " << size - 1 << ")\n";
    }
    inline void emptyStructure(const std::string& structureName, const std::string& operation){
        std::cerr << "[Error] Cannot perform '" << operation << "' on empty " << structureName << "\n";
    }
    inline void keyNotFound(const std::string& key){
        std::cerr << "[Error] Key not found: \"" << key << "\"\n";
    }
    inline void allocationFailed(const std::string& context){
        std::cerr << "[Error] Memory allocation failed in: " << context << "\n";
    }
    inline void outOfBounds(const std::string& context){
        std::cerr << "[Error] Out of bounds access in: " << context << "\n";
    }
} 
