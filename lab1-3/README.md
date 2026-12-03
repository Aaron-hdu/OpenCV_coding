# lab1-3 · 小圆孔连通域计数 / Connected-component small-hole counting

## 实验目的与方法 / Objective and method

读取 2182.png，用 5×5 高斯平滑及 Otsu 反向二值化提取暗区，手写 8 邻域两遍扫描标记。保留面积 500～10000 像素、宽高比 0.8～1.25、填充率至少 0.65 且不接触边界的区域，得到 4 个小圆孔。

Read 2182.png, smooth with a 5×5 Gaussian filter, and use inverted Otsu thresholding to extract dark regions. Apply handwritten 8-neighbor two-pass labeling. Keep components with areas of 500–10000 pixels, aspect ratios of 0.8–1.25, fill ratios of at least 0.65 and no border contact, yielding 4 small circular holes.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab1-3
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`2182.png`：输入。`2182_counted.png`：4 个小圆孔的圆形标记与编号。

`2182.png`: input. `2182_counted.png`: circle markers and labels for 4 small holes.

## 结果预览 / Result preview

![lab1-3 result](2182_counted.png)

[返回总说明 / Repository guide](../README.md)
