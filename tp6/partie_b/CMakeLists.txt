cmake_minimum_required(VERSION 3.28)

project(ModulesTP6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(demo main.cpp)

target_sources(demo
    PRIVATE
    FILE_SET CXX_MODULES
    TYPE CXX_MODULES
    FILES regles.cppm
)

target_compile_options(demo PRIVATE -fmodules-ts)
