cmake_minimum_required(VERSION 3.10)
project(LastFrontier CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB SOURCES src/*.cpp)
add_executable(last_frontier ${SOURCES})
target_include_directories(last_frontier PRIVATE include)
if(NOT MSVC)
  target_compile_options(last_frontier PRIVATE -Wall -Wextra -Wpedantic)
endif()
