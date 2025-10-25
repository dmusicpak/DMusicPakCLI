cmake_minimum_required(VERSION 3.15)
project(DMusicPakCLI VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Find DMusicPak library
# First try to find installed package
find_package(DMusicPak QUIET)

if(NOT DMusicPak_FOUND)
    # If not found, try to find it in parent directory or common locations
    message(STATUS "DMusicPak not found via find_package, searching manually...")

    # Check common locations
    set(DMUSICPAK_SEARCH_PATHS
            "${CMAKE_CURRENT_SOURCE_DIR}/../dmusicpak"
            "${CMAKE_CURRENT_SOURCE_DIR}/../DMusicPakCPP"
            "$ENV{HOME}/dmusicpak"
            "/usr/local"
            "/usr"
    )

    foreach(SEARCH_PATH ${DMUSICPAK_SEARCH_PATHS})
        if(EXISTS "${SEARCH_PATH}/include/dmusicpak/dmusicpak.h")
            set(DMUSICPAK_INCLUDE_DIR "${SEARCH_PATH}/include")
            message(STATUS "Found DMusicPak headers at: ${DMUSICPAK_INCLUDE_DIR}")

            # Try to find library
            find_library(DMUSICPAK_LIBRARY
                    NAMES dmusicpak libdmusicpak
                    PATHS
                    "${SEARCH_PATH}/build/lib"
                    "${SEARCH_PATH}/lib"
                    "${SEARCH_PATH}/out/lib"
                    NO_DEFAULT_PATH
            )

            if(DMUSICPAK_LIBRARY)
                message(STATUS "Found DMusicPak library at: ${DMUSICPAK_LIBRARY}")
                break()
            endif()
        endif()
    endforeach()

    if(NOT DMUSICPAK_INCLUDE_DIR OR NOT DMUSICPAK_LIBRARY)
        message(FATAL_ERROR "DMusicPak library not found! Please install it or set DMUSICPAK_ROOT.")
    endif()
endif()

# Source files
set(CLI_SOURCES
        src/main.cpp
)

# Create executable
add_executable(dmusicpak-cli ${CLI_SOURCES})

# Include directories
target_include_directories(dmusicpak-cli PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link libraries
if(DMusicPak_FOUND)
    target_link_libraries(dmusicpak-cli PRIVATE DMusicPak::dmusicpak)
else()
    target_include_directories(dmusicpak-cli PRIVATE ${DMUSICPAK_INCLUDE_DIR})
    target_link_libraries(dmusicpak-cli PRIVATE ${DMUSICPAK_LIBRARY})
endif()

# Platform-specific settings
if(WIN32)
    target_compile_definitions(dmusicpak-cli PRIVATE _CRT_SECURE_NO_WARNINGS)
    # Add console subsystem for proper stdin/stdout
    if(MSVC)
        set_target_properties(dmusicpak-cli PROPERTIES
                LINK_FLAGS "/SUBSYSTEM:CONSOLE"
        )
    endif()
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(dmusicpak-cli PRIVATE /W4 /utf-8)
else()
    target_compile_options(dmusicpak-cli PRIVATE -Wall -Wextra -pedantic)
endif()

# Installation
install(TARGETS dmusicpak-cli
        RUNTIME DESTINATION bin
)

# Print configuration
message(STATUS "")
message(STATUS "DMusicPak CLI Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Install prefix: ${CMAKE_INSTALL_PREFIX}")
if(DMusicPak_FOUND)
    message(STATUS "  DMusicPak: Found via find_package")
else()
    message(STATUS "  DMusicPak include: ${DMUSICPAK_INCLUDE_DIR}")
    message(STATUS "  DMusicPak library: ${DMUSICPAK_LIBRARY}")
endif()
message(STATUS "")