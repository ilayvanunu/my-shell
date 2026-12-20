cmake_minimum_required(VERSION 3.13)

project(my-shell C)

file(GLOB_RECURSE SOURCE_FILES src/*.c src/*.h)

set(CMAKE_C_STANDARD 23)

# Write build/compile_commands.json, so editor tools (clangd) use the same flags as the compiler.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(shell ${SOURCE_FILES})

# Turn on compiler warnings: they catch many C bugs early.
target_compile_options(shell PRIVATE -Wall -Wextra)

# GNU readline (line editing, history, Tab completion).
# On macOS, Homebrew installs it outside the system folders, so we look there first
# (HINTS are searched before the system paths, which on macOS hold libedit's imitation).
# On Linux, the system paths are enough.
set(READLINE_HINTS /opt/homebrew/opt/readline /usr/local/opt/readline)
find_path(READLINE_INCLUDE_DIR readline/readline.h HINTS ${READLINE_HINTS} PATH_SUFFIXES include)
find_library(READLINE_LIBRARY readline HINTS ${READLINE_HINTS} PATH_SUFFIXES lib)
if(NOT READLINE_INCLUDE_DIR OR NOT READLINE_LIBRARY)
    message(FATAL_ERROR "GNU readline not found (macOS: brew install readline)")
endif()

# The header is for the compiler, the library file for the linker.
target_include_directories(shell PRIVATE ${READLINE_INCLUDE_DIR})
target_link_libraries(shell PRIVATE ${READLINE_LIBRARY})
