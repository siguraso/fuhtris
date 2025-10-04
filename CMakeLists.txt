cmake_minimum_required(VERSION 3.30)
project(fuhtris C)

set(CMAKE_C_STANDARD 11)

add_subdirectory(external/glfw)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

include_directories("external/stb_image/include")
include_directories("external/miniaudio/include")

set(SOURCES
    src/main.c
    src/gfx/texture.c
    src/gfx/vao.c
    src/gfx/bo.c
    src/gfx/renderer.c
    src/globalelements/text.c
    src/gfx/shaders/shader.c
    src/logic/score.c
    src/logic/grid.c
    src/logic/level.c
    src/logic/random.c
    src/gfx/texture.c
    src/sfx/sound.c
    src/logic/fuhtramino.c
    src/scenes/scene.c
    src/scenes/ingame/ingame.c
    src/scenes/ingame/nextbox.c
    src/globalelements/backdrop.c
    src/scenes/ingame/fallingblock.c
    src/scenes/ingame/gridblocks.c
    src/scenes/ingame/block.c
    src/scenes/ingame/statistics.c
    src/scenes/levelselect/levelselect.c
    src/scenes/levelselect/cursor.c
    src/scenes/scorescreen/scorescreen.c
    src/scenes/scorescreen/rocket.c
)

add_executable(fuhtris ${SOURCES})

target_link_libraries(fuhtris PRIVATE glfw glad)
