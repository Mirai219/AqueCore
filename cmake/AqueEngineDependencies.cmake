# Third-party dependencies are pinned as Git submodules under
# AqueCore/vendor. GLFW and spdlog ship their own CMake projects; glad and
# Dear ImGui are defined here because upstream does not provide CMakeLists.

set(AQUE_REQUIRED_VENDOR_FILES
    "${AQUE_VENDOR_DIR}/glfw/include/GLFW/glfw3.h"
    "${AQUE_VENDOR_DIR}/spdlog/include/spdlog/spdlog.h"
    "${AQUE_VENDOR_DIR}/imgui/imgui.h"
    "${AQUE_VENDOR_DIR}/glad/src/glad.c"
    "${AQUE_VENDOR_DIR}/glm/glm/glm.hpp"
    "${AQUE_VENDOR_DIR}/freetype/include/ft2build.h"
    "${AQUE_VENDOR_DIR}/entt/entt/entt.hpp"
    "${AQUE_VENDOR_DIR}/json/nlohmann/json.hpp"
)

foreach(vendor_file IN LISTS AQUE_REQUIRED_VENDOR_FILES)
    if(NOT EXISTS "${vendor_file}")
        message(FATAL_ERROR
            "Missing third-party dependency file:\n  ${vendor_file}\n"
            "Run: git submodule update --init --recursive"
        )
    endif()
endforeach()

# ---------------------------------------------------------------------------
# GLFW
# ---------------------------------------------------------------------------
set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_BUILD_DOCS OFF)
set(GLFW_INSTALL OFF)

add_subdirectory(
    "${AQUE_VENDOR_DIR}/glfw"
    "${CMAKE_BINARY_DIR}/_deps/glfw-build"
    EXCLUDE_FROM_ALL
)

if(NOT TARGET glfw::glfw)
    add_library(glfw::glfw ALIAS glfw)
endif()

target_compile_definitions(glfw PRIVATE _CRT_SECURE_NO_WARNINGS)
aqc_mark_third_party(glfw)

# ---------------------------------------------------------------------------
# spdlog
#
# The previous Premake build only used spdlog's headers, so link the upstream
# header-only interface target instead of compiling the static library.
# ---------------------------------------------------------------------------
set(SPDLOG_BUILD_EXAMPLE OFF)
set(SPDLOG_BUILD_EXAMPLE_HO OFF)
set(SPDLOG_BUILD_TESTS OFF)
set(SPDLOG_BUILD_TESTS_HO OFF)
set(SPDLOG_BUILD_BENCH OFF)
set(SPDLOG_BUILD_SHARED OFF)
set(SPDLOG_ENABLE_PCH OFF)
set(SPDLOG_INSTALL OFF)

add_subdirectory(
    "${AQUE_VENDOR_DIR}/spdlog"
    "${CMAKE_BINARY_DIR}/_deps/spdlog-build"
    EXCLUDE_FROM_ALL
)

# ---------------------------------------------------------------------------
# glad
# ---------------------------------------------------------------------------
add_library(glad STATIC "${AQUE_VENDOR_DIR}/glad/src/glad.c")
add_library(glad::glad ALIAS glad)
target_include_directories(glad PUBLIC
    "$<BUILD_INTERFACE:${AQUE_VENDOR_DIR}/glad/include>"
)
target_compile_features(glad PUBLIC c_std_99)
aqc_mark_third_party(glad)

# ---------------------------------------------------------------------------
# GLM (header-only math)
# ---------------------------------------------------------------------------
if(NOT TARGET glm::glm)
    add_library(aque_glm INTERFACE)
    target_include_directories(aque_glm INTERFACE
        "$<BUILD_INTERFACE:${AQUE_VENDOR_DIR}/glm>"
    )
    add_library(glm::glm ALIAS aque_glm)
    set_target_properties(aque_glm PROPERTIES FOLDER "ThirdParty")
endif()

# ---------------------------------------------------------------------------
# FreeType
# ---------------------------------------------------------------------------
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
set(FT_ENABLE_ERROR_STRINGS ON CACHE BOOL "" FORCE)
set(SKIP_INSTALL_ALL ON CACHE BOOL "" FORCE)

add_subdirectory(
    "${AQUE_VENDOR_DIR}/freetype"
    "${CMAKE_BINARY_DIR}/_deps/freetype-build"
    EXCLUDE_FROM_ALL
)

if(TARGET freetype)
    aqc_mark_third_party(freetype)
endif()

# ---------------------------------------------------------------------------
# Dear ImGui (core only)
#
# The GLFW/OpenGL3 backends are compiled as part of AqueCore from
# AqueCore/src/AqueCore/ImGui, exactly as the Premake build did.
# ---------------------------------------------------------------------------
set(AQUE_IMGUI_DIR "${AQUE_VENDOR_DIR}/imgui")

add_library(imgui STATIC
    "${AQUE_IMGUI_DIR}/imgui.cpp"
    "${AQUE_IMGUI_DIR}/imgui_demo.cpp"
    "${AQUE_IMGUI_DIR}/imgui_draw.cpp"
    "${AQUE_IMGUI_DIR}/imgui_tables.cpp"
    "${AQUE_IMGUI_DIR}/imgui_widgets.cpp"
)
add_library(imgui::imgui ALIAS imgui)
target_include_directories(imgui PUBLIC
    "$<BUILD_INTERFACE:${AQUE_IMGUI_DIR}>"
)
target_compile_features(imgui PUBLIC cxx_std_11)
aqc_mark_third_party(imgui)
