# Keep the old Premake output shape: bin/<Config>/<target>/<artifact>.
function(aqc_set_output_dirs target)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${AQUE_ROOT_DIR}/bin/$<CONFIG>/${target}"
        LIBRARY_OUTPUT_DIRECTORY "${AQUE_ROOT_DIR}/bin/$<CONFIG>/${target}"
        ARCHIVE_OUTPUT_DIRECTORY "${AQUE_ROOT_DIR}/bin/$<CONFIG>/${target}"
    )
endfunction()

function(aqc_mark_third_party target)
    aqc_set_output_dirs(${target})
    set_target_properties(${target} PROPERTIES FOLDER "ThirdParty")
endfunction()
