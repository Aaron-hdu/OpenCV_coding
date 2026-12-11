#include "../common/vision_utils.hpp"

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::read("../OpenCV_hw01/gqwy.jpeg");

        // equalizeHist 接收单通道图像。按原有 BGR 次序分离、均衡并合并。
        // equalizeHist accepts one channel. Split, equalize, and merge in BGR order.
        std::vector<cv::Mat> channels;
        cv::split(source, channels);
        for (auto& channel : channels)
            cv::equalizeHist(channel, channel);
        cv::Mat equalized;
        cv::merge(channels, equalized);

        lab::save("01_equalized.png", equalized);
        std::cout << "lab3-2 三通道直方图均衡 / Three-channel histogram equalization\n"
                  << "输出 / Output: " << equalized.cols << " x " << equalized.rows
                  << ", " << equalized.channels() << " channels\n"
                  << "结果 / Result: 01_equalized.png\n";
        if (display) {
            lab::show("lab3-2 | Source", source);
            lab::show("lab3-2 | Equalized BGR", equalized);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
