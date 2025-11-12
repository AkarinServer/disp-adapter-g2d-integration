#!/bin/bash
# D1 G2D 驱动编译脚本

set -e

echo "=== D1 G2D 驱动编译脚本 ==="
echo ""

# 检查是否在目标系统上
if [ ! -d "/lib/modules/$(uname -r)/build" ]; then
    echo "错误: 未找到内核构建目录"
    echo "请安装内核头文件: sudo apt install linux-headers-$(uname -r)"
    exit 1
fi

KERNEL_DIR="/lib/modules/$(uname -r)/build"
CURRENT_DIR=$(pwd)

echo "内核目录: $KERNEL_DIR"
echo "当前目录: $CURRENT_DIR"
echo ""

# 清理之前的构建
echo "=== 清理之前的构建 ==="
make -C "$KERNEL_DIR" M="$CURRENT_DIR" clean 2>/dev/null || true
echo ""

# 编译驱动
echo "=== 编译 G2D 驱动 ==="
make -C "$KERNEL_DIR" M="$CURRENT_DIR" modules

if [ $? -eq 0 ]; then
    echo ""
    echo "=== 编译成功 ==="
    echo "生成的模块文件:"
    ls -lh *.ko 2>/dev/null || echo "未找到 .ko 文件"
    echo ""
    echo "=== 模块信息 ==="
    for ko in *.ko; do
        if [ -f "$ko" ]; then
            echo "文件: $ko"
            modinfo "$ko" | grep -E "filename|description|author|depends" | head -5
            echo ""
        fi
    done
else
    echo ""
    echo "=== 编译失败 ==="
    echo "如果是因为 g2d_d1.c 的问题，可以："
    echo "1. 编辑 Makefile，注释掉 g2d_d1.o"
    echo "2. 使用原始的 g2d.c（但设备树时钟可能不工作）"
    exit 1
fi

