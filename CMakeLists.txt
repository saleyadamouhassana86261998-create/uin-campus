cmake_minimum_required(VERSION 3.20)

project(UIN_Campus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(UIN_ENABLE_WARNINGS "Activer les avertissements du compilateur" ON)

add_library(uincampus_options INTERFACE)

target_compile_features(uincampus_options
    INTERFACE cxx_std_23
)

if(UIN_ENABLE_WARNINGS)
    target_compile_options(uincampus_options
        INTERFACE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

add_subdirectory(src)
add_subdirectory(app)
