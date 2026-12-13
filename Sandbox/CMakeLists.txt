add_executable(Sandbox
    src/Sandbox.cpp
)

target_link_libraries(Sandbox PRIVATE AqueCore)
target_compile_features(Sandbox PRIVATE cxx_std_20)
target_compile_definitions(Sandbox PRIVATE AQC_PLATFORM_WINDOWS)

aqc_set_output_dirs(Sandbox)

add_custom_command(TARGET Sandbox POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${AQUE_ROOT_DIR}/assets"
        "$<TARGET_FILE_DIR:Sandbox>/assets"
    COMMENT "Copying assets to Sandbox output directory"
)

set_target_properties(Sandbox PROPERTIES
    FOLDER "Apps"
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:Sandbox>"
)
