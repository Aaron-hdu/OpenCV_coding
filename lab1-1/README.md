# lab1-1 · 回形针连通域计数 / Connected-component paper-clip counting

## 实验目的与方法 / Objective and method

读取 2181.png 的灰度图；使用 Otsu 反向二值化提取暗色回形针；手写 8 邻域两遍扫描，并通过并查集合并等价标签。过滤面积小于 100 像素的噪声和接触图像边界的区域，标注编号，得到 13 个回形针。

Read 2181.png as grayscale and use inverted Otsu thresholding to extract dark paper clips. Apply a handwritten 8-neighbor two-pass algorithm with union-find. Reject components below 100 pixels and components touching the image border, then label the 13 detected clips.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab1-1
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`2181.png`：输入。`2181_counted.png`：13 个回形针的框选与编号。

`2181.png`: input. `2181_counted.png`: bounding boxes and labels for 13 clips.

## 结果预览 / Result preview

![lab1-1 result](2181_counted.png)

[返回总说明 / Repository guide](../README.md)
