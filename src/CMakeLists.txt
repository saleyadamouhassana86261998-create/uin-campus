configure_file(
    config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/config.hpp
)

add_library(uincampus_core
carte_campus.cpp

    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    import.cpp
    csv.cpp
    ue.cpp
    semestre.cpp
    etudiant.cpp
    personne.cpp
    notificateur.cpp
    annuaire.cpp
    evaluation.cpp
    promotion.cpp
    enseignant.cpp
    departement.cpp
    administratif.cpp
    examen.cpp
    matricule.cpp
    matrice.cpp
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
