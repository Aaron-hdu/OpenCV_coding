# OpenCV_demo · OpenCV 环境与绘图 / OpenCV environment and drawing

## 实验目的与方法 / Objective and method

验证 OpenCV 链接与绘图功能，输出版本号，在 600×400 图像上绘制 Hello, OpenCV!。不需要外部输入图片。

Verify OpenCV linking and drawing, print its version, and draw Hello, OpenCV! on a 600×400 image. No external input image is required.

## 编译运行 / Build and run

从仓库根目录执行 / Run from the repository root:

```bash
cd OpenCV_demo
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
# 可选：打开窗口，按任意键结束 / Optional: display windows; press any key to exit
./opencv_demo.out --show
```

请在本目录运行，图片使用相对路径。环境为 macOS、Clang、C++17 和 OpenCV 5；如果使用 OpenCV 4，把 `opencv5` 改为 `opencv4`。默认保存结果并退出。公共辅助代码位于仓库 `common/` 中，请保留完整仓库结构。

Run from this directory because image paths are relative. The verified environment is macOS, Clang, C++17 and OpenCV 5. For OpenCV 4, replace `opencv5` with `opencv4`. The default run saves results and exits. Shared helpers are located in the repository's `common/` directory; retain the full repository structure.

## 输入与输出 / Input and output

`hello.png`：程序生成的示例图像。

`hello.png`: generated demonstration image.

## 结果预览 / Result preview

![OpenCV_demo result](hello.png)

[返回总说明 / Repository guide](../README.md)
