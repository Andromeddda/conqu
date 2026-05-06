cmake_minimum_required(VERSION 3.5)
project(ConcurrencySnippets)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB CXX_SRC "*.cpp")
file(GLOB CXX_HEADERS "*.h")

add_library(${PROJECT_NAME} ${CXX_SRC} ${CXX_HEADERS})

target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR})