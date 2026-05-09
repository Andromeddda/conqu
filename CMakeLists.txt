cmake_minimum_required(VERSION 3.10)
project(conqu LANGUAGES C CXX ASM)

include(cmake/CollectSources.cmake)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_subdirectory(library)

enable_testing()
add_subdirectory(tests)

