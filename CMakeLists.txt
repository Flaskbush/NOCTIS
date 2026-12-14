cmake_minimum_required(VERSION 3.24)

project(ZJuice VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

add_library(glad STATIC
    external/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    external/glad/include
)

find_package(OpenGL REQUIRED)

add_executable(ZJuice
    src/main.c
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

