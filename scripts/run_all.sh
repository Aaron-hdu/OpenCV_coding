#!/bin/bash
set -euo pipefail

# 使用 README 中相同的 Clang + pkg-config 命令逐个编译运行。
# Compile and run every project with the same Clang + pkg-config command as the README.
repo_dir="$(cd "$(dirname "$0")/.." && pwd)"
opencv_package="${OPENCV_PKG:-opencv5}"
if ! pkg-config --exists "$opencv_package"; then
    printf '找不到 / Cannot find pkg-config package: %s\n' "$opencv_package" >&2
    exit 1
fi

for project in OpenCV_demo demo2 OpenCV_hw01 lab1-1 lab1-2 lab1-3 lab2-1 lab2-2 lab2-3 lab2-4 lab3-1 lab3-2 lab3-3; do
    printf '\n[%s]\n' "$project"
    (
        cd "$repo_dir/$project"
        clang++ -std=c++17 -Wall -Wextra main.cpp -o opencv_demo.out $(pkg-config --cflags --libs "$opencv_package")
        ./opencv_demo.out
    )
done
