# lab2-3 · 照片倾斜矫正 / Photograph deskewing

## 实验目的与方法 / Objective and method

以 3914.png 为输入，用 HSV（S≥35、V≥25）分离彩色照片与白色留边，做 5×5 闭运算，并清除最外层边框。取最大轮廓的凸包，用周长 2% 的容差拟合四边形；自动排序为左上、右上、右下、左下。通过 getPerspectiveTransform 和 warpPerspective（双三次插值）恢复水平照片。输入照片为正方形，输出边长取检测到的四边长度平均值。倾角来自照片上边沿在图像坐标系中的方向。

Use 3914.png. Separate the colored photograph from white padding with HSV S≥35 and V≥25, apply a 5×5 closing operation, and clear the outer border. Take the convex hull of the largest contour and approximate a quadrilateral with a tolerance of 2% of its perimeter. Order corners as top-left, top-right, bottom-right and bottom-left. Use getPerspectiveTransform and warpPerspective with bicubic interpolation to level the image. The input photograph is square; set the output side to the average detected edge length. Report the top-edge angle in image coordinates.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab2-3
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`3914.png`：原始倾斜照片。`01_mask.png`：照片掩膜。`02_corners.png`：四角检测与顺序。`03_corrected.png`：矫正照片。`geometry.csv`：原图坐标系中的四角坐标。

`3914.png`: original tilted photograph. `01_mask.png`: photo mask. `02_corners.png`: detected corner order. `03_corrected.png`: corrected photograph. `geometry.csv`: four corners in original-image coordinates.

## 本次运行 / Verified run

本次检测到的照片上边沿倾角约 **8.50°**，输出 **543×543** 的水平正方形照片。角点由输入轮廓自动检测，不是手工填写。

The detected top-edge tilt was approximately **8.50°**. The corrected square photograph is **543×543** pixels. Corners are detected from the input contour rather than entered manually.

## 结果预览 / Result preview

![lab2-3 result](03_corrected.png)

[返回总说明 / Repository guide](../README.md)
