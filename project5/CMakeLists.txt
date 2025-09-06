cmake_minimum_required(VERSION 3.25)
project(project5)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(project5
        dlist.h
        Instr.h
        sam.cpp DlistImpl.h)
