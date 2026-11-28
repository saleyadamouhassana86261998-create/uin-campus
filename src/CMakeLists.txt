configure_file(
    config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/config.hpp
)

add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
)

add_library(uin::core ALIAS uincampus_core)

target_include_directories(uincampus_core
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(uincampus_core
    PUBLIC uincampus_options
)

target_precompile_headers(uincampus_core PRIVATE
    <format>
    <print>
    <string>
    <string_view>
    <vector>
)
