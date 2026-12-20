# My Shell

A POSIX-style shell written in C, built from scratch to learn how shells, processes and C work.

## Requirements

- A C compiler with C23 support (Apple clang or a recent GCC/Clang)
- CMake 3.13 or newer
- GNU readline (line editing, history and Tab completion)

On macOS (with [Homebrew](https://brew.sh)):

```sh
brew install cmake readline
```

On Debian/Ubuntu:

```sh
sudo apt install build-essential cmake libreadline-dev
```

On macOS, the build uses Homebrew's GNU readline, not the system's `libedit`.

## Build and run

The quickest way builds the shell and starts it:

```sh
./run.sh
```

Or step by step:

```sh
cmake -B build -S .    # configure (once, or after changing CMakeLists.txt)
cmake --build build    # compile into build/shell
./build/shell          # run
```

Type `exit` or press Ctrl-D to leave.
