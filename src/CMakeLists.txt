set(TARGET "${CMAKE_PROJECT_NAME}")

add_executable(${TARGET}
    main.cpp
    App.cpp
    FaceDetector.cpp
    Filters.cpp
    Load.cpp
    Overlay.cpp
)
target_link_libraries(${TARGET} PRIVATE ${DEPENDENCIES})

set(MODEL "face_detection_yunet_2026may.onnx")
target_compile_definitions(${TARGET} PRIVATE MODEL_NAME="${MODEL}")
foreach(resource IN ITEMS ${MODEL} LICENSE)
    configure_file("../resources/${resource}" "resources/${resource}" COPYONLY)
endforeach()

if(CMAKE_CONFIGURATION_TYPES)
    add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_BINARY_DIR}/resources"
            "$<TARGET_FILE_DIR:${TARGET}>/resources"
        VERBATIM
    )
endif()
