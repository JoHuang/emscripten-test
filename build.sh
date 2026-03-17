#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="build"

echo "=== 清除舊的建置目錄 ==="
rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR"

echo "=== 使用 emcmake 設定 CMake ==="
emcmake cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release

echo "=== 建置 ==="
cmake --build "$BUILD_DIR" --parallel

echo ""
echo "=== 建置完成 ==="
echo "輸出檔案："
ls -lh "$BUILD_DIR"/demo.*

echo ""
echo "=== 啟動本地伺服器 ==="
echo "請在瀏覽器開啟 http://localhost:8080/demo.html"
echo "（按 Ctrl+C 停止）"
python3 -m http.server 8080 --directory "$BUILD_DIR"
