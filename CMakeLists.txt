cmake_minimum_required(VERSION 3.13)

project(my-shell C)

file(GLOB_RECURSE SOURCE_FILES src/*.c src/*.h)

set(CMAKE_C_STANDARD 23)

add_executable(shell ${SOURCE_FILES})

# Turn on compiler warnings: they catch many C bugs early.
target_compile_options(shell PRIVATE -Wall -Wextra)
