#!/bin/sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$ROOT_DIR/build"

./premake5.osx gmake
./premake5.osx ecc
cd "$ROOT_DIR"
make config=debug_arm64
