cmake_minimum_required(VERSION 3.30)
project(fuhtris C)

set(CMAKE_C_STANDARD 11)

add_subdirectory(external/glfw)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

include_directories("external/stb_image/include")


add_executable(fuhtris src/main.c)

target_link_libraries(fuhtris PRIVATE glfw glad)
