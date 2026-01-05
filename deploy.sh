#!/bin/bash
# Deploy script - 复制所有必需文件到 build 目录

SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )"
BUILD_DIR="$SCRIPT_DIR/build"

echo "Deploying Sciter App..."

# 创建 ui 目录
mkdir -p "$BUILD_DIR/ui"

# 复制 UI 文件
echo "Copying UI files..."
cp "$SCRIPT_DIR/ui/index.html" "$BUILD_DIR/ui/"
cp "$SCRIPT_DIR/ui/style.css" "$BUILD_DIR/ui/" 2>/dev/null || true

# 确保 libsciter.dylib 存在
if [ ! -f "$BUILD_DIR/libsciter.dylib" ]; then
    echo "Error: libsciter.dylib not found. Please build first."
    exit 1
fi

# 重新签名
echo "Code signing..."
codesign -s - -f "$BUILD_DIR/libsciter.dylib" 2>&1 | grep -v "already signed"
codesign -s - -f "$BUILD_DIR/MySciterApp" 2>&1 | grep -v "already signed"

echo "✓ Deployment complete!"
echo "You can now run: ./build/MySciterApp"
