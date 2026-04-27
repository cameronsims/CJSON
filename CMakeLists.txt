cmake_minimum_required(VERSION 3.10)

project(CJSON C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(CJSON STATIC
    "include/CJSON.h"
    "src/CJSON.c"
    "include/CJSON_BSTree.h" 
    "src/CJSON_BSTree.c"
    "include/CJSON_Objects.h"
    "include/CJSON_Stack.h"
    "src/CJSON_Stack.c")

target_include_directories(CJSON
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

if (MSVC)
    target_compile_options(CJSON PRIVATE /W4)
else()
    target_compile_options(CJSON PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Add tests
add_subdirectory(tests)