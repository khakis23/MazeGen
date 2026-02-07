cmake_minimum_required(VERSION 4.0)
project(Mazes)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# aStar static lib
add_library(aStar STATIC
        algos/aStar/src/aStar.cpp
)
target_include_directories(aStar PUBLIC
        ${CMAKE_SOURCE_DIR}/algos/aStar/include
)

# MazeGen static lib
add_library(MazeGen STATIC
        algos/MazeGen/MazeGen.cpp
)
target_include_directories(MazeGen PUBLIC
        ${CMAKE_SOURCE_DIR}/algos/MazeGen
        ${CMAKE_SOURCE_DIR}/algos/MazeGen/DisjointSets
)

# Executable
add_executable(Mazes main.cpp)
target_link_libraries(Mazes PRIVATE aStar MazeGen)
