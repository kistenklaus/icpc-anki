######################################################################
# @author      : karl (karlsasssie@gmail.com)
# @file        : CMakeLists
# @created     : Friday Apr 07, 2023 15:39:05 CEST
######################################################################

cmake_minimum_required(VERSION 3.5)
project(main CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)

add_executable(main main.cpp)

add_executable(a1 a1.cpp)
add_executable(a2 a2.cpp)
add_executable(a3 a3.cpp)
add_executable(a4 a4.cpp)
add_executable(a5 a5.cpp)
add_executable(a6 a6.cpp)
add_executable(a7 a7.cpp)
add_executable(a8 a8.cpp)

