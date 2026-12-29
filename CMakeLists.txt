cmake_minimum_required(VERSION 3.20)
project(ElseWinds LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Pin a known-good SDL3 release (update the tag later if needed)
FetchContent_Declare(
  SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG        release-3.4.22
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SDL3)

add_executable(engine
    src/main.cpp
    src/Entity.cpp
    src/Combat.cpp
)
target_link_libraries(engine PRIVATE SDL3::SDL3)

# Optional: helpful warnings
if(MSVC)
  target_compile_options(engine PRIVATE /W4)
else()
  target_compile_options(engine PRIVATE -Wall -Wextra -Wpedantic)
endif()
