# lab3-1 · Gamma 校正 / Gamma correction

## 实验目的与方法 / Objective and method

使用逐像素计算和查表两种方法实现 Gamma 校正。每个 8 位通道值 `p` 按 `round(255 × (p / 255.0)^γ)` 映射。逐像素法对每个通道值计算幂，查表法预先计算 0～255 的 256 个结果，再用原像素值作下标。两种方法采用相同的取整规则，本次取 **γ = 0.5** 提亮暗部。

Implement gamma correction by direct computation and by table lookup. Map each 8-bit channel value `p` using `round(255 × (p / 255.0)^γ)`. The direct method evaluates the power for each sample. The lookup method precomputes the 256 values for 0–255 and uses each input sample as an index. Both methods use the same rounding rule. This run uses **γ = 0.5** to brighten shadows.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd lab3-1
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。如果使用 OpenCV 4，将 `opencv5` 改为 `opencv4`。

Run from this directory because image paths are relative. For OpenCV 4, replace `opencv5` with `opencv4`.

## 输入与输出 / Input and output

- [portrait.png](portrait.png) 是第十一周课件第 2 页左侧的原图裁剪。
- [01_direct.png](01_direct.png) 是逐像素计算结果，[02_lut.png](02_lut.png) 是查表结果。

- [portrait.png](portrait.png) is the left-hand source panel cropped from slide 2 of the Week 11 deck.
- [01_direct.png](01_direct.png) is the direct result and [02_lut.png](02_lut.png) is the lookup result.

## 本次运行 / Verified run

两张输出图的最大通道值差为 **0**，暗侧脸部细节更明显。

The maximum sample difference between the two outputs was **0**, and more detail is visible on the shadowed side of the face.

## 结果预览 / Result preview

![lab3-1 source](portrait.png) ![lab3-1 result](02_lut.png)

[返回总说明 / Repository guide](../README.md)
