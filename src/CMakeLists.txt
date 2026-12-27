set(TARGET "${CMAKE_PROJECT_NAME}")

add_executable(${TARGET}
    main.cpp
    App.cpp
    FaceDetector.cpp
    Filters.cpp
    ParseCli.cpp
    Overlay.cpp
)
target_link_libraries(${TARGET} PRIVATE ${DEPENDENCIES})
