cmake_minimum_required(VERSION 3.16)
project(MySDL3App)
set(CMAKE_CXX_STANDARD 17)

# Point CMake to Homebrew prefix (required for SDL3)
set(CMAKE_PREFIX_PATH "/opt/homebrew/opt/sdl3")

find_package(SDL3 REQUIRED CONFIG)

add_executable(app
    src/main.cpp
)

target_link_libraries(app
    PRIVATE SDL3::SDL3
)