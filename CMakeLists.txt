cmake_minimum_required(VERSION 3.24)

project(AqueEngine VERSION 0.1.0 LANGUAGES C CXX)

# FreeType's upstream CMake project still declares compatibility with 3.5.
if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.0)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)
endif()

if(NOT WIN32)
    message(FATAL_ERROR "AqueCore only supports Windows.")
endif()

# The previous Premake workspace used staticruntime "off" (/MD, /MDd).
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    add_compile_options(/utf-8)
endif()

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(AQUE_BUILD_SANDBOX "Build the Sandbox example application" ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(AQUE_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
set(AQUE_VENDOR_DIR "${AQUE_ROOT_DIR}/AqueCore/vendor")

list(APPEND CMAKE_MODULE_PATH "${AQUE_ROOT_DIR}/cmake")
include(AqueEngineHelpers)
include(AqueEngineDependencies)

add_subdirectory(AqueCore)

if(AQUE_BUILD_SANDBOX)
    add_subdirectory(Sandbox)
    set_property(DIRECTORY "${AQUE_ROOT_DIR}" PROPERTY VS_STARTUP_PROJECT Sandbox)
endif()
