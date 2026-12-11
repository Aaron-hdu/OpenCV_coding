#include "../common/gamma.hpp"
#include "../common/vision_utils.hpp"

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::read("underexposed.jpg");
        constexpr double gamma = 0.30;
        cv::Mat corrected;
        cv::LUT(source, lab::gammaTable(gamma), corrected);

        // 放大课件原图右侧包含文字的区域。
        // Enlarge the region containing text on the right of the supplied image.
        const cv::Rect textRegion(870, 265, 315, 68);
        if ((textRegion & cv::Rect(0, 0, source.cols, source.rows)) != textRegion)
            throw std::runtime_error("图片尺寸不匹配 / Unexpected image dimensions");
        cv::Mat detail;
        cv::resize(corrected(textRegion), detail, {}, 2.0, 2.0, cv::INTER_CUBIC);

        lab::save("01_corrected.png", corrected);
        lab::save("02_text_detail.png", detail);
        std::cout << "lab3-3 欠曝图像 Gamma 校正 / Gamma correction of an underexposed image\n"
                  << "Gamma: " << gamma << "\n"
                  << "结果 / Results: 01_corrected.png, 02_text_detail.png\n";
        if (display) {
            lab::show("lab3-3 | Source", source);
            lab::show("lab3-3 | Gamma corrected", corrected);
            lab::show("lab3-3 | Text detail", detail);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
