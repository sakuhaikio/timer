cmake_minimum_required(VERSION 3.16)
project(timer LANGUAGES CXX)

add_library(timer INTERFACE)
target_include_directories(timer INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
