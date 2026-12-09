
cmake_minimum_required(VERSION 3.20)

project(ShapesPlugin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(shapes
    src/main.cpp
    src/canvas.cpp
    src/plugin_manager.cpp
)

add_library(circle SHARED
    plugins/cirlce/circle.cpp
)

add_library(rectangle SHARED
    plugins/rectangle/rectangle.cpp
)

target_compile_definitions(circle PRIVATE BUILDING_PLUGIN)
target_compile_definitions(rectangle PRIVATE BUILDING_PLUGIN)

set_target_properties(circle rectangle PROPERTIES
    PREFIX ""
)

set_target_properties(circle rectangle PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
)
