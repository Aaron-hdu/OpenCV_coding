#include "../common/gamma.hpp"
#include "../common/vision_utils.hpp"

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::read("portrait.png");
        constexpr double gamma = 0.5;
        cv::Mat direct(source.size(), source.type());
        cv::Mat lookup(source.size(), source.type());
        const cv::Mat table = lab::gammaTable(gamma);
        const auto* entries = table.ptr<uchar>(0);
        const int samplesPerRow = source.cols * source.channels();

        // 逐通道值计算一次幂运算，并用同一输入值查询 LUT。
        // Compute the power for each channel value and use that value to index the LUT.
        for (int row = 0; row < source.rows; ++row) {
            const auto* input = source.ptr<uchar>(row);
            auto* directRow = direct.ptr<uchar>(row);
            auto* lookupRow = lookup.ptr<uchar>(row);
            for (int col = 0; col < samplesPerRow; ++col) {
                directRow[col] = lab::gammaIntensity(input[col], gamma);
                lookupRow[col] = entries[input[col]];
            }
        }

        const double maxDifference = cv::norm(direct, lookup, cv::NORM_INF);
        if (maxDifference != 0)
            throw std::runtime_error("两种输出不一致 / The two outputs differ");
        lab::save("01_direct.png", direct);
        lab::save("02_lut.png", lookup);
        std::cout << "lab3-1 Gamma 校正 / Gamma correction\n"
                  << "Gamma: " << gamma << "\n"
                  << "最大像素差 / Maximum sample difference: " << maxDifference << "\n"
                  << "结果 / Results: 01_direct.png, 02_lut.png\n";
        if (display) {
            lab::show("lab3-1 | Source", source);
            lab::show("lab3-1 | Direct computation", direct);
            lab::show("lab3-1 | Lookup table", lookup);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
