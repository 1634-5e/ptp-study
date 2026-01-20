#!/bin/bash
# build.sh - Linux/macOS 构建脚本

set -e

PROJECT_NAME="SIB9ToPTPConverter"
BUILD_DIR="build"

echo "Building $PROJECT_NAME..."

# 创建构建目录
mkdir -p $BUILD_DIR
cd $BUILD_DIR

# 配置项目
cmake .. -DCMAKE_BUILD_TYPE=Release

# 编译项目
make -j$(nproc)

echo "Build completed successfully!"
echo "Executable located at: $BUILD_DIR/SIB9ToPTPConverter"