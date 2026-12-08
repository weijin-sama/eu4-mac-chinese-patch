#!/bin/bash
# 在 x86_64 Linux 上运行单元测试（把汇编桩改成 ELF 符号名后，用假的游戏函数驱动补丁代码）
set -e
cd "$(dirname "$0")"
mkdir -p ../build/tests
sed 's/\b_\(g_\|stub_\|cnt_\|eu4cn_\)/\1/g' ../src/stubs.S > ../build/tests/stubs_elf.S
CC="${CC:-gcc} -Wl,-z,noexecstack"
$CC -O1 -w -Wno-implicit-function-declaration input_test.c input_harness.S ../build/tests/stubs_elf.S -o ../build/tests/input_test
$CC -O1 -w render_test.c render_harness.S ../build/tests/stubs_elf.S -o ../build/tests/render_test
echo "== 输入 / 全屏测试";  ../build/tests/input_test 2>/dev/null | tail -1
echo "== 文字 / 地图测试";  ../build/tests/render_test 2>/dev/null | tail -1
