cmake_minimum_required(VERSION 3.28.3)
project(glplot)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_library(REQUIRED OpenGL)
find_library(REQUIRED cimgui)
find_library(REQUIRED glfw)

add_subdirectory(headers)
add_subdirectory(include/cglm)

include_directories(
include/glad
include/cglm/include
headers/)

add_library(glad include/glad/glad.c)

add_executable(main src/main.c)
add_executable(circleGen src/circleGen.c)

target_link_libraries(circleGen
PUBLIC m)

target_link_libraries(main 
PUBLIC ${OPENGL_gl_LIBRARY}
PUBLIC glfw
PUBLIC glad
PUBLIC cglm
PUBLIC m
PUBLIC shaders)

