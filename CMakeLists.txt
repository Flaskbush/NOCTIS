
cmake_minimum_required(VERSION 3.24)

project(NOCTIS VERSION 0.1.0 LANGUAGES C CXX)

# ==================================================
# Language Standards
# ==================================================

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==================================================
# GLFW
# ==================================================

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

# ==================================================
# GLAD 2
# ==================================================

add_library(glad STATIC
    external/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    external/glad/include
)

# ==================================================
# OpenGL
# ==================================================

find_package(OpenGL REQUIRED)

# ==================================================
# NOCTIS Executable
# ==================================================

add_executable(NOCTIS
    src/main.cpp

    # Core
    src/Noctis/Core/Application.cpp

    # Platform
    src/Noctis/Platform/Window.cpp

    # Renderer
    src/Noctis/Renderer/Renderer.cpp
)

# ==================================================
# Include Directories
# ==================================================

target_include_directories(NOCTIS PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

# ==================================================
# Compile Definitions
# ==================================================

target_compile_definitions(NOCTIS PRIVATE
    GLFW_INCLUDE_NONE
)

# ==================================================
# Linking
# ==================================================

target_link_libraries(NOCTIS PRIVATE
    glfw
    glad
    OpenGL::GL
)

# ==================================================
# Compiler Warnings
# ==================================================

target_compile_options(NOCTIS PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)
