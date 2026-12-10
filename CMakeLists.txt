cmake_minimum_required(VERSION 3.21..4.3)
project(GoEngine LANGUAGES C CXX)

# Requires C23 and C+++17 in this project
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(GO_DIR ${CMAKE_SOURCE_DIR})

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${GO_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${GO_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${GO_DIR}/lib)

include_directories("${CMAKE_SOURCE_DIR}/include")

add_link_options(-fuse-ld=lld)

add_subdirectory(${GO_DIR}/src)
add_subdirectory(${GO_DIR}/test)

