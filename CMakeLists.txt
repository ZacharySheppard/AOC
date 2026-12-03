cmake_minimum_required(VERSION 3.25)

project(AOC LANGUAGES CXX)

set(AOC_YEAR "2026")
set(AOC_DAY "02")
set(INPUT_FILENAME "input.txt")

add_executable(aoc "${AOC_YEAR}/${AOC_DAY}/main.cpp")


set_target_properties(aoc PROPERTIES
    CXX_STANDARD 26
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(aoc PRIVATE 
    "${PROJECT_SOURCE_DIR}/include"
)

target_compile_definitions(aoc PRIVATE
    INPUT_FILE_NAME="${INPUT_FILENAME}"
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(aoc PRIVATE -Wno-c23-extensions)
    
endif()

