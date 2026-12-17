
cmake_minimum_required(VERSION 3.24)

project(ZJuice VERSION 0.1.0 LANGUAGES C CXX)

# C
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# GLFW configuration
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

# GLAD
add_library(glad STATIC
    external/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    external/glad/include
)

# OpenGL
find_package(OpenGL REQUIRED)

# .EXE
add_executable(ZJuice
    src/main.cpp
)

target_compile_definitions(ZJuice PRIVATE GLFW_INCLUDE_NONE)

target_link_libraries(ZJuice PRIVATE
    glfw
    glad
    OpenGL::GL
)

target_compile_options(ZJuice PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

