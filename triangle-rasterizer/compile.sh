#!/bin/bash

set -e

ROOT_DIR=$(dirname "$0")

if [ -d "$ROOT_DIR/build" ]; then
    echo "Limpiando build anterior..."
    rm -rf "$ROOT_DIR/build"
fi

mkdir "$ROOT_DIR/build"
cd "$ROOT_DIR/build"
cmake ..
make

