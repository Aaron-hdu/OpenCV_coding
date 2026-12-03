# lab2-1 · 霍夫线段检测 / Hough line-segment detection

## 实验目的与方法 / Objective and method

以附件 3913.png 为输入，检测金属工件的有限直线段。裁剪区域为 (x=642, y=302, w=790, h=590)，不包含窗口边框。先用 HSV 黄色范围 H=18～45、S≥70、V≥100 提取人工标注，5×5 膨胀后用半径 3 的 Telea 修复。再做 5×5 高斯滤波（sigma=1.2）、Canny（40/100）和 HoughLinesP（rho=1、theta=1°、票数阈值 25、最短长度 40、最大间隙 12）。对方向差小于 3°、距离小于 5 像素且重叠的线段去重。所有角度基于图像坐标（x 向右，y 向下）。

Use the attached 3913.png to detect finite straight segments on the metal part. Crop (x=642, y=302, w=790, h=590), excluding the window border. Extract yellow overlays with HSV H=18–45, S≥70 and V≥100, dilate with a 5×5 kernel, then apply Telea inpainting with radius 3. Apply 5×5 Gaussian smoothing (sigma=1.2), Canny (40/100), and HoughLinesP (rho=1, theta=1°, vote threshold=25, minimum length=40, maximum gap=12). Suppress overlapping segments whose directions differ by less than 3° and whose line distances are below 5 pixels. Angles use image coordinates (x right, y down).

> 输入来源说明：附件中已有黄色结果线，程序先去除标注再重新检测。修复会估计被遮挡像素，因此本实验基于重建的截图输入，不是未标注的相机原片。裁剪区域和参数针对随附图片设置，换图时需调整。
> Input provenance: yellow result lines already exist in the attachment. The program removes them before running detection again. Inpainting estimates covered pixels, so this experiment uses a reconstructed screenshot rather than an unannotated camera original. Crop coordinates and parameters target the bundled image and must be adjusted for different inputs.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab2-1
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`3913.png`：完整附件。`01_source.png`：窗口裁剪。`02_annotation_mask.png`：黄色标注掩膜。`03_cleaned.png`：修复输入。`04_canny.png`：边缘图。`05_segments.png`：检测结果。`segments.csv`：裁剪坐标系中的端点、长度和角度。

`3913.png`: original attachment. `01_source.png`: viewport crop. `02_annotation_mask.png`: yellow-overlay mask. `03_cleaned.png`: reconstructed input. `04_canny.png`: edge map. `05_segments.png`: detected segments. `segments.csv`: endpoints, lengths and angles in cropped-image coordinates.

## 本次运行 / Verified run

本次 OpenCV 5 运行检测到 **5 条线段**：外侧两条长边、内槽两条直边和右端短边。截图边框已排除。

The verified OpenCV 5 run detected **5 segments**: two outer long edges, two straight slot edges and the right short edge. The screenshot frame is excluded.

## 结果预览 / Result preview

![lab2-1 result](05_segments.png)

[返回总说明 / Repository guide](../README.md)
