add_executable(Sandbox
    src/Sandbox.cpp
)

target_link_libraries(Sandbox PRIVATE AqueCore)
target_compile_features(Sandbox PRIVATE cxx_std_20)
target_compile_definitions(Sandbox PRIVATE AQC_PLATFORM_WINDOWS)

aqc_set_output_dirs(Sandbox)

set_target_properties(Sandbox PROPERTIES
    FOLDER "Apps"
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
