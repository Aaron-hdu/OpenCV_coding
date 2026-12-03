# lab2-2 · Canny 边缘与霍夫长边检测 / Canny edges and Hough long-edge detection

## 实验目的与方法 / Objective and method

以附件 3912.png 右侧的工件窗口为输入，裁剪 (x=1119, y=372, w=752, h=562)。HSV 掩膜和 Telea 修复参数与 lab2-1 一致。高斯平滑（5×5、sigma=1.2）后执行 Canny（40/100）和标准 HoughLines（rho=1、theta=0.25°、票数阈值 85）。从 Otsu 前景的最大轮廓最小外接矩形估计工件长轴，只选择与长轴相差不超过 5°、位于两侧外缘 10 像素范围内的候选直线；最终显示两条长边并延伸到窗口边界。

Use the right-hand workpiece viewport in 3912.png, cropped at (x=1119, y=372, w=752, h=562). HSV masking and Telea parameters match lab2-1. After Gaussian smoothing (5×5, sigma=1.2), apply Canny (40/100) and standard HoughLines (rho=1, theta=0.25°, vote threshold=85). Estimate the major axis from the minimum-area rectangle of the largest Otsu foreground contour. Select one Hough line on each outer side, within 5° of the major axis and 10 pixels of the expected outer edge. Extend the two long edges to the viewport boundaries.

> 输入来源说明：附件中已有黄色结果线，程序先去除标注再重新检测。修复会估计被遮挡像素，因此本实验基于重建的截图输入，不是未标注的相机原片。裁剪区域和参数针对随附图片设置，换图时需调整。
> Input provenance: yellow result lines already exist in the attachment. The program removes them before running detection again. Inpainting estimates covered pixels, so this experiment uses a reconstructed screenshot rather than an unannotated camera original. Crop coordinates and parameters target the bundled image and must be adjusted for different inputs.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab2-2
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`3912.png`：完整附件。`01_source.png`、`02_annotation_mask.png`、`03_cleaned.png`：裁剪及预处理。`04_canny.png`：Canny 边缘。`05_long_edges.png`：两条长边。`long_edges.csv`：裁剪坐标系中的 rho、法线角 theta、直线倾角（单位为度）。

`3912.png`: original attachment. `01_source.png`, `02_annotation_mask.png`, `03_cleaned.png`: crop and preprocessing. `04_canny.png`: Canny edges. `05_long_edges.png`: two long edges. `long_edges.csv`: rho, normal angle theta and line tilt in cropped-image coordinates (angles in degrees).

## 本次运行 / Verified run

本次运行检测到 **2 条长边**，直线倾角分别约为 **5.75° 和 6.75°**；Canny 图同时保留工件外轮廓和内部孔槽轮廓。

The verified run detected **2 long edges** with line angles of approximately **5.75° and 6.75°**. The Canny map retains both the outer silhouette and the internal holes/slot.

## 结果预览 / Result preview

![lab2-2 result](05_long_edges.png)

[返回总说明 / Repository guide](../README.md)
