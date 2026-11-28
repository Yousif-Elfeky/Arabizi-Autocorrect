cmake_minimum_required(VERSION 3.20)
project(Arabizi-Autocorrect VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_subdirectory(HashTable)
add_subdirectory(AutoCorrect)

add_executable(Arabizi-Autocorrect
    main.cpp
)
target_link_libraries(Arabizi-Autocorrect
    PRIVATE
        HashTable
        AutoCorrect
)