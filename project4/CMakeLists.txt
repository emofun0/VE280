cmake_minimum_required(VERSION 3.25)
project(project4)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(project4
        binaryTree.cpp
        binaryTree.h
        compress.cpp
        decompress.cpp
        huffmanTree.cpp
        huffmanTree.h testTree.cpp)
