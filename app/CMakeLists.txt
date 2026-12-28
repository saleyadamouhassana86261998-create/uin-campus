add_executable(uin-campus
    main.cpp
)

target_link_libraries(uin-campus
    PRIVATE uin::core
)

install(TARGETS uin-campus
    RUNTIME DESTINATION bin
)
add_executable(demo_carte
    demo_carte.cpp
)

target_link_libraries(demo_carte
    PRIVATE uin::core
)
add_executable(demo_etudiant
    demo_etudiant.cpp
)

target_link_libraries(demo_etudiant
    PRIVATE uin::core
)
add_executable(demo_cycle_vie demo_cycle_vie.cpp)
target_link_libraries(demo_cycle_vie PRIVATE uin::core)
add_executable(demo_losange demo_losange.cpp)

add_executable(demo_monitorat demo_monitorat.cpp)


add_executable(demo_personnes demo_personnes.cpp)
target_link_libraries(demo_personnes PRIVATE uin::core)

add_executable(demo_notifications demo_notifications.cpp)
target_link_libraries(demo_notifications PRIVATE uin::core)

add_executable(demo_annuaire demo_annuaire.cpp)
target_link_libraries(demo_annuaire PRIVATE uin::core)

add_executable(demo_evaluation demo_evaluation.cpp)
target_link_libraries(demo_evaluation PRIVATE uin::core)
add_executable(demo_saisie demo_saisie.cpp)
target_link_libraries(demo_saisie PRIVATE uin::core)

add_executable(demo_tableau_notes demo_tableau_notes.cpp)
target_link_libraries(demo_tableau_notes PRIVATE uin::core)

add_executable(demo_performances demo_performances.cpp)
target_link_libraries(demo_performances PRIVATE uin::core)
add_executable(demo_promotion demo_promotion.cpp)
target_link_libraries(demo_promotion PRIVATE uin::core)

add_executable(demo_examen demo_examen.cpp)
target_link_libraries(demo_examen PRIVATE uin::core)
add_executable(demo_matricule demo_matricule.cpp)
target_link_libraries(demo_matricule PRIVATE uin::core)

add_executable(demo_matrice demo_matrice.cpp)
target_link_libraries(demo_matrice PRIVATE uin::core)

add_executable(demo_note demo_note.cpp)
target_link_libraries(demo_note PRIVATE uin::core)

add_executable(demo_departement demo_departement.cpp)
target_link_libraries(demo_departement PRIVATE uin::core)

add_executable(demo_semestre demo_semestre.cpp)
target_link_libraries(demo_semestre PRIVATE uin::core)
add_executable(demo_import demo_import.cpp)
target_link_libraries(demo_import PRIVATE uin::core)
add_executable(demo_csv demo_csv.cpp)
target_link_libraries(demo_csv PRIVATE uin::core)
