# demo2 · 独立 OpenCV 环境检查 / Standalone OpenCV environment check

## 实验目的与方法 / Objective and method

保留课程中的第二个独立环境检查项目。生成灰色背景、绿色文字的 600×400 图片，检查编译和图像写入。

Retain the second standalone course environment check. Generate a 600×400 image with a gray background and green text to verify compilation and image writing.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd demo2
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`hello.png`：程序生成的示例图像。

`hello.png`: generated demonstration image.

## 结果预览 / Result preview

![demo2 result](hello.png)

[返回总说明 / Repository guide](../README.md)
