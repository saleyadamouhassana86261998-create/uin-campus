add_executable(uin-campus
    main.cpp
)

target_link_libraries(uin-campus
    PRIVATE uin::core
)

install(TARGETS uin-campus
    RUNTIME DESTINATION bin
)
