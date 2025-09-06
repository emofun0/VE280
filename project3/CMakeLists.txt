cmake_minimum_required(VERSION 3.25)
project(project3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(project3
        card.cpp
        card.h
        deck.h
        example.cpp
        hand.h
        player.h
        rand.cpp
        rand.h deck.cpp hand.cpp player.cpp blackjack.cpp)
