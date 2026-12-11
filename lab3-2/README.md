# lab3-2 · 三通道直方图均衡 / Three-channel histogram equalization

## 实验目的与方法 / Objective and method

用 `cv::split` 将 8 位 BGR 图像拆成三个单通道，再分别调用 `cv::equalizeHist`，最后用 `cv::merge` 按 B、G、R 的顺序合并。独立均衡会改变通道之间的相对强度，因此也可能改变颜色。

Use `cv::split` to separate an 8-bit BGR image into three single-channel images. Apply `cv::equalizeHist` to each channel, then use `cv::merge` in B, G, R order. Independent equalization changes the relative channel intensities and can shift colors.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab3-2
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。如果使用 OpenCV 4，将 `opencv5` 改为 `opencv4`。

Run from this directory because image paths are relative. For OpenCV 4, replace `opencv5` with `opencv4`.

## 输入与输出 / Input and output

复用仓库已有的 [gqwy.jpeg](../OpenCV_hw01/gqwy.jpeg) 作为彩色输入，输出 [01_equalized.png](01_equalized.png)。

Use the repository's existing [gqwy.jpeg](../OpenCV_hw01/gqwy.jpeg) as the color input and save the result as [01_equalized.png](01_equalized.png).

## 本次运行 / Verified run

输出仍为 **1600×1066** 的三通道彩色图。暗部衣物细节更清楚，部分肤色随各通道独立映射而改变。

The result remains a **1600×1066** three-channel color image. Dark clothing shows more detail, and some skin tones shift as the channels are mapped independently.

## 结果预览 / Result preview

![lab3-2 result](01_equalized.png)

[返回总说明 / Repository guide](../README.md)
