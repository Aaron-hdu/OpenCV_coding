#include "../common/vision_utils.hpp"

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        cv::Mat image = lab::read("gqwy.jpeg");
        // 逐像素将 B、G、R 三个通道减半 / Halve each B, G and R channel per pixel.
        for (int y = 0; y < image.rows; ++y) {
            for (int x = 0; x < image.cols; ++x) {
                auto& pixel = image.at<cv::Vec3b>(y, x);
                for (int c = 0; c < 3; ++c) pixel[c] /= 2;
            }
        }
        lab::save("gqwy_halved.png", image);
        std::cout << "OpenCV_hw01 通道减半 / Channel halving\n结果 / Result: gqwy_halved.png\n";
        if (display) {
            lab::show("OpenCV_hw01 | Halved channels", image);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
