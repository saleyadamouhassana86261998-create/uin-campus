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
