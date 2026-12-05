#!/bin/sh
#
# Build the shell and run it.
# Usage: ./run.sh

set -e # Stop if any step fails

cd "$(dirname "$0")"

cmake -B build -S .
cmake --build build

exec ./build/shell "$@"
