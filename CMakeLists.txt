cmake_minimum_required(VERSION 3.20)
project(ElseWinds LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Use the SDL3 that pacman installed
find_package(SDL3 REQUIRED CONFIG)

add_executable(engine
    src/main.cpp
    src/Entity.cpp
    src/Combat.cpp
)

# Copy assets next to the executable (optional)
add_custom_command(TARGET engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:engine>/assets
)

target_link_libraries(engine PRIVATE SDL3::SDL3)

if(MSVC)
  target_compile_options(engine PRIVATE /W4)
else()
  target_compile_options(engine PRIVATE -Wall -Wextra -Wpedantic)
endif()