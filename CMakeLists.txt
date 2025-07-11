cmake_minimum_required(VERSION 3.30)
project(fuhtris C)

set(CMAKE_C_STANDARD 11)

add_subdirectory(external/glfw)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

include_directories("external/stb_image/include")

set(SOURCES
    src/main.c
    src/gfx/text.c
    src/gfx/shaders/shader.c
    src/logic/score.c
    src/logic/grid.c
    src/logic/level.c
    src/logic/random.c
    src/gfx/texture.c
    src/logic/fuhtramino.c
    src/gfx/nextbox.c
    src/gfx/backdrop.c
    src/gfx/block.c
)

add_executable(fuhtris ${SOURCES})

target_link_libraries(fuhtris PRIVATE glfw glad)
