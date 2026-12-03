# lab2-4 · 手册倾斜与透视矫正 / Manual deskewing and perspective rectification

## 实验目的与方法 / Objective and method

读取随附的实验室安全手册照片。用 HSV（H=85～125、S≥65、V≥35）提取蓝色封面，17×17 闭运算连接印刷图案中的间隙。取最大轮廓凸包，以周长 2% 的容差拟合四角，排序后通过透视变换将封面映射为正立矩形。输出宽、高分别取相对两边中的较大长度，双三次插值采样。此方法适用于此图的蓝色封面与木色桌面；未标定物理长宽或镜头畸变，不保证真实比例。

Read the bundled laboratory safety manual photograph. Segment the blue cover using HSV H=85–125, S≥65 and V≥35, then close gaps in the printed design with a 17×17 kernel. Find the largest contour, compute its convex hull, and approximate four corners with a tolerance of 2% of the perimeter. Sort the corners and use a perspective transform to obtain an upright rectangular cover. Estimate width and height from the larger of each pair of opposite edges, using bicubic sampling. This method targets the blue cover on the wooden desk in this image. Physical aspect ratio and lens distortion are not calibrated.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab2-4
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`ac5e31b44b4248ff693175d636624f1c.jpg`：原始照片。`01_blue_mask.png`：蓝色封面掩膜。`02_corners.png`：封面四角。`03_corrected.png`：矫正封面。`geometry.csv`：原图坐标系中的四角坐标。

`ac5e31b44b4248ff693175d636624f1c.jpg`: original photograph. `01_blue_mask.png`: blue-cover mask. `02_corners.png`: cover corners. `03_corrected.png`: rectified cover. `geometry.csv`: four corners in original-image coordinates.

## 本次运行 / Verified run

本次自动检测四角并输出 **621×844** 的正立矩形封面，桌面背景已移除，标题文字恢复水平。长宽为像素估计值。

Four corners were detected automatically, producing an upright **621×844** rectangular cover. The desk background is removed and the title is level. Dimensions are pixel-based estimates.

## 结果预览 / Result preview

![lab2-4 result](03_corrected.png)

[返回总说明 / Repository guide](../README.md)
