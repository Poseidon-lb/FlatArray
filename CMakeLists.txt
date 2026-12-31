cmake_minimum_required(VERSION 3.28.3)

set(project_name example)
set(CMAKE_CXX_STANDARD 20)

project(${project_name})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${project_name} example/example.cpp)

target_compile_features(${project_name} PUBLIC cxx_std_20)

target_include_directories(${project_name} PUBLIC ./include)