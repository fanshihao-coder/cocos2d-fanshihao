#!/bin/bash
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"
GAME_EXE="$BUILD_DIR/bin/Debug/CardGame/CardGame"

echo "==> 构建项目..."
cd "$BUILD_DIR"
make -j$(nproc)

echo "==> 启动 CardGame..."
cd "$BUILD_DIR/bin/Debug/CardGame"
exec ./CardGame "$@"
