cmake_minimum_required(VERSION 3.20)

project(CHIP8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 REQUIRED CONFIG)

add_executable(CHIP8
    main.cpp
    Chip8.cpp
    Display.cpp
    Audio.cpp
)

target_link_libraries(CHIP8 PRIVATE SDL3::SDL3)

set_target_properties(CHIP8 PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)
