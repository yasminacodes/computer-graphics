cmake_minimum_required(VERSION 3.10)
project(TriangleRasterizer C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/main.c
    src/triangle_rasterizer.c
)

add_executable(triangle_rasterizer ${SOURCES})

target_link_libraries(triangle_rasterizer -lm)
