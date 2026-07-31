cmake_minimum_required(VERSION 3.20)

project(collections_STL)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(collections_STL
    main.cpp
)

target_include_directories(collections_STL PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)