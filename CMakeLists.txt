cmake_minimum_required(VERSION 4.0.0)

set(project_name example)

project(${project_name})

add_executable(${project_name} main.cpp)

target_compile_features(${project_name} PRIVATE cxx_std_20)