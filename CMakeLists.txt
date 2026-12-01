cmake_minimum_required(VERSION 3.11)
project(pacman)

# Require modern C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#### Setup Directories ####

set(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

#### External Dependencies ####

add_subdirectory("lib/SFML")

#### Level System Library ####

add_library(tile_level STATIC
    tile_level_loader/level_system.hpp
    tile_level_loader/level_system.cpp
)

target_include_directories(tile_level PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/tile_level_loader"
)

target_link_libraries(tile_level PUBLIC sfml-graphics)

#### Game Engine Library ####

add_library(engine STATIC
    engine/game_system.hpp
    engine/game_system.cpp
    engine/ecm.hpp
    engine/ecm.cpp
    engine/renderer.hpp
    engine/renderer.cpp
)

target_include_directories(engine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/engine"
)

target_link_libraries(engine PUBLIC sfml-graphics)

#### Pacman Executable ####

#### Pacman Executable ####

add_executable(pacman
    main.cpp
    game_parameters.hpp
    scenes.hpp
    scenes.cpp
    components.hpp
    components.cpp
)

target_link_libraries(pacman PRIVATE
    engine
    tile_level
    sfml-graphics
)

#### Copy Runtime Resources ####

add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${PROJECT_SOURCE_DIR}/assets"
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/assets"
)

add_dependencies(pacman copy_resources)

#### Working Directory ####

set_target_properties(pacman PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
)