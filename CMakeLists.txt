cmake_minimum_required(VERSION 3.20)
project(humans_visualizer C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_C_FLAGS_RELEASE "-O3 -flto")

set(SOURCES
    src/humans.c
    src/memory.c
    src/prng.c
)

add_executable(humans ${SOURCES})

set_target_properties(humans PROPERTIES
    SUFFIX ".wasm"
    LINK_FLAGS "-nostdlib -Wl,--no-entry \
                -Wl,--export=init_buffer \
                -Wl,--export=generate_people \
                -Wl,--export=get_buffer \
                -Wl,--allow-undefined \
                -Wl,--initial-memory=142606336 \
                -Wl,--max-memory=142606336"
)

add_custom_command(TARGET humans POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy 
        $<TARGET_FILE:humans> 
        ${CMAKE_SOURCE_DIR}/dist/humans.wasm
    COMMENT "Copying humans.wasm to dist/"
)
