# 机器视觉技术及应用 · OpenCV 实验 / Machine Vision OpenCV Labs

使用 **C++17 + OpenCV** 完成的课程实验，包括像素操作、连通域计数、Canny 边缘、霍夫线段与长边检测、照片和文档的倾斜矫正、Gamma 校正与直方图均衡。每个项目均包含中英说明、源码和可直接运行的输入；结果图也保存在工程中。

Course experiments in **C++17 + OpenCV**: pixel operations, connected-component counting, Canny edges, Hough segments and long edges, photograph/document rectification, gamma correction, and histogram equalization. Every project includes bilingual documentation, source code and bundled input images. Generated results are included as well.

## 实验目录 / Experiments

| 项目与说明 / Project & guide | 内容 / Topic | 输入 / Input | 结果 / Result |
| --- | --- | --- | --- |
| [OpenCV_demo](OpenCV_demo/README.md) | OpenCV 版本与绘图 / Version and drawing | 程序生成 / Generated | [hello.png](OpenCV_demo/hello.png) |
| [demo2](demo2/README.md) | 独立环境检查示例 / Standalone environment check | 程序生成 / Generated | [hello.png](demo2/hello.png) |
| [OpenCV_hw01](OpenCV_hw01/README.md) | BGR 通道减半 / Halve BGR channels | [gqwy.jpeg](OpenCV_hw01/gqwy.jpeg) | [gqwy_halved.png](OpenCV_hw01/gqwy_halved.png) |
| [lab1-1](lab1-1/README.md) | 回形针连通域计数 / Paper-clip counting | [2181.png](lab1-1/2181.png) | [13 个 / 13 clips](lab1-1/2181_counted.png) |
| [lab1-2](lab1-2/README.md) | 硬币连通域计数 / Coin counting | [2183.png](lab1-2/2183.png) | [10 枚 / 10 coins](lab1-2/2183_counted.png) |
| [lab1-3](lab1-3/README.md) | 小圆孔连通域计数 / Small-hole counting | [2182.png](lab1-3/2182.png) | [4 个 / 4 holes](lab1-3/2182_counted.png) |
| [lab2-1](lab2-1/README.md) | 霍夫线段检测 / Hough line segments | [3913.png](lab2-1/3913.png) | [有限线段 / Finite segments](lab2-1/05_segments.png) |
| [lab2-2](lab2-2/README.md) | Canny 与霍夫长边检测 / Canny and Hough long edges | [3912.png](lab2-2/3912.png) | [Canny](lab2-2/04_canny.png) · [两条长边 / Two long edges](lab2-2/05_long_edges.png) |
| [lab2-3](lab2-3/README.md) | 照片倾斜矫正 / Photograph deskewing | [3914.png](lab2-3/3914.png) | [矫正照片 / Corrected photo](lab2-3/03_corrected.png) |
| [lab2-4](lab2-4/README.md) | 手册倾斜与透视矫正 / Manual deskewing and perspective rectification | [原始手册照片 / Manual photo](lab2-4/ac5e31b44b4248ff693175d636624f1c.jpg) | [矫正封面 / Rectified cover](lab2-4/03_corrected.png) |
| [lab3-1](lab3-1/README.md) | 逐像素与查表 Gamma 校正 / Direct and lookup-table gamma correction | [课件人像 / Portrait](lab3-1/portrait.png) | [逐像素 / Direct](lab3-1/01_direct.png) · [查表 / Lookup](lab3-1/02_lut.png) |
| [lab3-2](lab3-2/README.md) | 三通道直方图均衡 / Three-channel histogram equalization | [gqwy.jpeg](OpenCV_hw01/gqwy.jpeg) | [均衡图 / Equalized image](lab3-2/01_equalized.png) |
| [lab3-3](lab3-3/README.md) | 欠曝图像文字恢复 / Reading text in an underexposed image | [课件原图 / Source image](lab3-3/underexposed.jpg) | [校正整图 / Corrected image](lab3-3/01_corrected.png) · [文字放大 / Text detail](lab3-3/02_text_detail.png) |

实验编号、源码、窗口标题和文档链接使用一致的 `lab1-1`～`lab1-3`、`lab2-1`～`lab2-4`、`lab3-1`～`lab3-3` 名称。三个基础示例保留原目录名。

Lab IDs, source messages, window titles and documentation links consistently use `lab1-1` through `lab1-3`, `lab2-1` through `lab2-4`, and `lab3-1` through `lab3-3`. The three introductory examples retain their existing directory names.

## 编译与运行 / Build and run

已在 **macOS + Clang + OpenCV 5.0.0** 环境验证。沿用 `pkg-config` 编译方法。从仓库根目录进入要运行的实验目录，例如：

Verified with **macOS, Clang and OpenCV 5.0.0**. Use the existing `pkg-config` build method. From the repository root, enter the project directory, for example:

```bash
cd lab2-1
clang++ -std=c++17 main.cpp -o opencv_demo.out $(pkg-config --cflags --libs opencv5)
./opencv_demo.out
```

所有项目默认保存结果并退出；要查看 OpenCV 窗口，在编译后运行：

All projects save results and exit by default. To display OpenCV windows after compilation, run:

```bash
./opencv_demo.out --show
```

按任意键结束窗口预览。VS Code 中打开对应 `main.cpp`，选择 **编译并运行当前 OpenCV 实验** 任务，会编译并打开预览。请从对应实验目录运行程序，图片均使用相对路径，克隆到其他位置无需修改源码。共享代码位于 [common/](common/)，请保留完整仓库结构。

Press any key in an OpenCV window to finish the preview. In VS Code, open a project's `main.cpp` and run the **编译并运行当前 OpenCV 实验** task to compile and preview it. Run programs from their own project directories. Image paths are relative, so cloning to a different location requires no source edits. Shared code is in [common/](common/). Keep the repository structure intact.

若安装的是 OpenCV 4，将命令中的 `opencv5` 换成 `opencv4`；共享头文件已做版本条件处理。当前实际运行验证使用 OpenCV 5，未在 OpenCV 4 环境实测。VS Code 任务通过 PATH 查找 Clang 和 pkg-config，优先使用 `opencv5`，找不到时尝试 `opencv4`。

For OpenCV 4, replace `opencv5` with `opencv4`; the shared header handles the version-specific geometry include. Runtime verification used OpenCV 5; OpenCV 4 has not been tested here. The VS Code task finds Clang and pkg-config through PATH, preferring `opencv5` and falling back to `opencv4`.

从仓库根目录一次编译运行全部十三个项目：

Compile and run all thirteen projects from the repository root:

```bash
bash scripts/run_all.sh
# 使用 OpenCV 4 / For OpenCV 4:
OPENCV_PKG=opencv4 bash scripts/run_all.sh
```

脚本使用相同编译命令，并额外开启 `-Wall -Wextra`。源码、输入图片、结果图和 CSV 数据提交到 Git；本地可执行文件、调试符号和 `.DS_Store` 由 `.gitignore` 排除。

The script uses the same compiler command with `-Wall -Wextra` enabled. Source, input images, result images and CSV data are tracked in Git. Local executables, debug symbols and `.DS_Store` are excluded by `.gitignore`.

## 方法与输入说明 / Methods and input notes

- **lab1：** 灰度化和 Otsu 二值化后，使用手写的 **8 邻域两遍扫描 + 并查集** 标记连通域，再按面积、形状和边界条件筛选。
- **lab2-1 / lab2-2：** 附件是带黄色标记的课件截图。原图完整保留；程序裁出工件窗口，利用 HSV 掩膜和 Telea 修复去除黄色标注，再做高斯平滑、Canny 和霍夫检测。修复图是重建输入，不能等同于未标注的原始相机图。裁剪区域针对随附截图设置，换图时应调整。`lab2-1` 使用 `HoughLinesP` 输出线段端点；`lab2-2` 使用 `HoughLines` 输出两条长边的 rho/theta，并延伸到窗口边界。
- **lab2-3：** 利用彩色照片与白边的差异提取轮廓，检测四角并通过透视变换恢复水平正方形照片。
- **lab2-4：** 分割蓝色封面，检测四边形角点，通过透视变换恢复矩形封面。输出长宽由图像边长估计，未标定手册的真实尺寸或相机畸变。
- **lab3-1 / lab3-3：** 使用 `p_out = round(255 × (p_in / 255.0)^γ)`。`lab3-1` 比较逐像素计算与 256 项查表，`lab3-3` 用 γ = 0.30 提亮欠曝原图并放大隐藏文字区域。
- **lab3-2：** 拆分 B、G、R 三个通道，分别用 `equalizeHist` 均衡后再合成为彩色图像。

- **Lab 1:** Grayscale conversion and Otsu thresholding, followed by a handwritten **8-neighbor two-pass connected-component algorithm with union-find**, then area, shape and border filtering.
- **lab2-1 / lab2-2:** The attachments are annotated slide screenshots. Original files are preserved. The programs crop the workpiece viewport, remove yellow overlays with an HSV mask and Telea inpainting, then apply Gaussian smoothing, Canny and Hough detection. The inpainted images are reconstructed inputs, not original unannotated camera frames. Crop coordinates are specific to the bundled screenshots. `lab2-1` uses `HoughLinesP` for finite endpoints; `lab2-2` uses `HoughLines` for two rho/theta long edges extended to the viewport boundaries.
- **lab2-3:** Separate the colored photograph from its white padding, detect four corners, and apply a perspective transform to recover a level square image.
- **lab2-4:** Segment the blue cover, detect its quadrilateral corners, and rectify it to a rectangle. Output dimensions are estimated from image edge lengths; physical dimensions and lens distortion are not calibrated.
- **lab3-1 / lab3-3:** Use `p_out = round(255 × (p_in / 255.0)^γ)`. `lab3-1` compares direct computation with a 256-entry lookup table. `lab3-3` uses γ = 0.30 to brighten the underexposed image and enlarges the region containing the hidden text.
- **lab3-2:** Split the B, G and R channels, apply `equalizeHist` to each, then merge them into a color image.

详细参数、输出列表和结果预览见各实验目录的中英 README。

See each project's bilingual README for parameters, output files and result previews.
