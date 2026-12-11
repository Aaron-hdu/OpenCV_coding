# lab3-3 · 欠曝图像文字恢复 / Reading text in an underexposed image

## 实验目的与方法 / Objective and method

对课件原图使用 256 项 Gamma 查找表。使用 `p_out = round(255 × (p_in / 255.0)^γ)`，选取 **γ = 0.30** 拉开低灰度值之间的差异。放大矫正图右侧的文字区域，便于辨认。

Apply a 256-entry lookup table to the source image from the slide. Use `p_out = round(255 × (p_in / 255.0)^γ)` with **γ = 0.30** to increase the separation between low intensities. Enlarge the region on the right of the corrected image for reading.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab3-3
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。如果使用 OpenCV 4，将 `opencv5` 改为 `opencv4`。

Run from this directory because image paths are relative. For OpenCV 4, replace `opencv5` with `opencv4`.

## 输入与输出 / Input and output

- [underexposed.jpg](underexposed.jpg) 是第十一周课件第 5 页嵌入的完整原图。
- [01_corrected.png](01_corrected.png) 是整图 Gamma 校正结果，[02_text_detail.png](02_text_detail.png) 是文字区域的 2 倍放大图。

- [underexposed.jpg](underexposed.jpg) is the full image embedded on slide 5 of the Week 11 deck.
- [01_corrected.png](01_corrected.png) shows the full gamma-corrected image. [02_text_detail.png](02_text_detail.png) shows a 2× enlargement of the text region.

## 本次运行 / Verified run

**隐藏文字为「李竹老师超级帅」**，位于原图右侧偏上。

The hidden text reads **「李竹老师超级帅」** (“Teacher Li Zhu is super handsome”) and appears just above the midpoint on the right.

## 结果预览 / Result preview

![lab3-3 text detail](02_text_detail.png)

[返回总说明 / Repository guide](../README.md)
