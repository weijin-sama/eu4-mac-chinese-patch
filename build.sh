#!/bin/bash
# 编译 libeu4cn.dylib（x86_64，macOS 11+）
#  · macOS：需要 Xcode 命令行工具（xcode-select --install）
#  · Linux：需要 clang 和 ld64.lld（LLVM），用 src/libSystem.tbd 交叉链接
set -e
cd "$(dirname "$0")"
mkdir -p build
CFLAGS="--target=x86_64-apple-macos11 -O2 -fno-stack-protector -Wall -Wno-unused-parameter"
INSTALL_NAME="@executable_path/../Frameworks/libeu4cn.dylib"
if [ "$(uname)" = "Darwin" ]; then
  clang $CFLAGS -dynamiclib -install_name "$INSTALL_NAME" src/eu4cn.c src/stubs.S -o build/libeu4cn.dylib
else
  LD64="$(command -v ld64.lld || ls /usr/lib/llvm-*/bin/ld64.lld 2>/dev/null | tail -1)"
  [ -n "$LD64" ] || { echo "找不到 ld64.lld"; exit 1; }
  clang $CFLAGS -c src/eu4cn.c -o build/eu4cn.o
  clang --target=x86_64-apple-macos11 -c src/stubs.S -o build/stubs.o
  "$LD64" -arch x86_64 -platform_version macos 11.0 11.0 -dylib -adhoc_codesign \
    -install_name "$INSTALL_NAME" -o build/libeu4cn.dylib build/eu4cn.o build/stubs.o src/libSystem.tbd
fi
echo "已生成 build/libeu4cn.dylib"
