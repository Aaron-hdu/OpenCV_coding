# lab1-2 · 硬币连通域计数 / Connected-component coin counting

## 实验目的与方法 / Objective and method

读取 2183.png，用 5×5 高斯滤波平滑背景纹理，再用 Otsu 普通二值化提取亮色硬币。手写 8 邻域两遍扫描和并查集标记，过滤面积小于 500 像素的亮斑，得到 10 枚硬币。

Read 2183.png, smooth background texture with a 5×5 Gaussian filter, and apply ordinary Otsu thresholding to extract bright coins. Label components using a handwritten 8-neighbor two-pass algorithm with union-find, discard bright regions below 500 pixels, and count 10 coins.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab1-2
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`2183.png`：输入。`2183_counted.png`：10 枚硬币的框选与编号。

`2183.png`: input. `2183_counted.png`: bounding boxes and labels for 10 coins.

## 结果预览 / Result preview

![lab1-2 result](2183_counted.png)

[返回总说明 / Repository guide](../README.md)
