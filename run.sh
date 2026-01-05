#!/bin/bash
# Sciter App launcher

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
BUILD_DIR="$SCRIPT_DIR/build"

# 切换到 build 目录以确保能找到 libsciter.dylib
cd "$BUILD_DIR"

# 运行应用
./MySciterApp
