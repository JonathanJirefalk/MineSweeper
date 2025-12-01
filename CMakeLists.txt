cmake_minimum_required(VERSION 4.0)
project(MineSweeper)

set(CMAKE_CXX_STANDARD 20)

add_executable(MineSweeper main.cpp
        Game.h
        Game.cpp
        Board.cpp
        Board.h
        Tile.cpp
        Tile.h)
