cmake_minimum_required(VERSION 3.16)

# Project definition
project(game LANGUAGES CXX)

# C++ configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find all .cpp files recursively
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/*.cpp"
)

# Create executable
add_executable(game ${SOURCES})

# Compiler flags
if(MSVC)
    target_compile_options(game PRIVATE
        /W4
        /GR-
    )
else()
    target_compile_options(game PRIVATE
        -Wall
        -Wextra
        -Wno-missing-field-initializers
        -fno-rtti
    )
endif()

# Include directories
include_directories(
    "${PROJECT_SOURCE_DIR}/raylib/src"
)


# Library directories
target_link_directories(game PRIVATE
    "${PROJECT_SOURCE_DIR}/raylib/src"
)

# Platform-specific linking
if(WIN32)
    target_link_libraries(game PRIVATE
        raylib
        winmm
        gdi32
    )
elseif(UNIX AND NOT APPLE)
    target_link_libraries(game PRIVATE
        raylib
        GL
        m
        pthread
        X11
    )
endif()

# Build raylib
add_custom_target(raylib
    COMMAND ${CMAKE_MAKE_PROGRAM} clean
    COMMAND ${CMAKE_MAKE_PROGRAM}
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/raylib/src"
)

# Run executable
add_custom_target(run
    COMMAND $<TARGET_FILE:game>
    DEPENDS game
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)