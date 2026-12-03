#include "../common/vision_utils.hpp"

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        std::cout << "OpenCV 版本 / OpenCV version: " << CV_VERSION << '\n';
        cv::Mat image(400, 600, CV_8UC3, cv::Scalar(60, 60, 60));
        cv::putText(image, "Hello, OpenCV!", cv::Point(100, 210),
                    cv::FONT_HERSHEY_SIMPLEX, 1.2, cv::Scalar(0, 255, 0), 2);
        lab::save("hello.png", image);
        std::cout << "结果 / Result: hello.png\n";
        if (display) {
            lab::show("OpenCV_demo | Hello, OpenCV!", image);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
