# OpenCV_hw01 · 逐像素 BGR 通道减半 / Per-pixel BGR channel halving

## 实验目的与方法 / Objective and method

读取随附的 gqwy.jpeg，逐行逐列遍历像素，将 B、G、R 通道分别做整数除以 2。保存处理结果，并支持窗口预览。

Read the bundled gqwy.jpeg, visit every pixel, and divide each B, G and R channel by two using integer division. Save the result and optionally preview it in a window.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd OpenCV_hw01
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`gqwy.jpeg`：输入。`gqwy_halved.png`：各通道减半后的结果。

`gqwy.jpeg`: input. `gqwy_halved.png`: result after halving all channels.

## 结果预览 / Result preview

![OpenCV_hw01 result](gqwy_halved.png)

[返回总说明 / Repository guide](../README.md)
