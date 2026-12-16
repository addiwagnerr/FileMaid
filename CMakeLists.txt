cmake_minimum_required(VERSION 3.20)

project(FileMaid VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(FileMaid 
    src/main.cpp
    src/models/FileNode.cpp
    src/models/DirectoryNode.cpp
    src/scanner/DirectoryScanner.cpp
    src/analytics/FileClassifier.cpp
    src/analytics/FileMaid.cpp)

target_include_directories(FileMaid PRIVATE include)