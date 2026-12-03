#include "../common/vision_utils.hpp"

#include <fstream>

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::read("ac5e31b44b4248ff693175d636624f1c.jpg");
        cv::Mat hsv, mask;
        cv::cvtColor(source, hsv, cv::COLOR_BGR2HSV);
        // 蓝色封面与木质桌面分离；闭运算连接封面中的白色文字与图案。
        // Segment the blue cover from the wooden desk; close gaps in its printed design.
        cv::inRange(hsv, cv::Scalar(85, 65, 35), cv::Scalar(125, 255, 255), mask);
        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE,
                         cv::getStructuringElement(cv::MORPH_RECT, cv::Size(17, 17)));
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        if (contours.empty()) throw std::runtime_error("未找到蓝色封面 / No blue cover found");
        const auto largest = std::max_element(contours.begin(), contours.end(), [](const auto& a, const auto& b) {
            return cv::contourArea(a) < cv::contourArea(b);
        });
        std::vector<cv::Point> hull, polygon;
        cv::convexHull(*largest, hull);
        cv::approxPolyDP(hull, polygon, 0.02 * cv::arcLength(hull, true), true);
        if (polygon.size() != 4) throw std::runtime_error("未找到封面四角 / Could not detect four cover corners");
        std::vector<cv::Point2f> points(polygon.begin(), polygon.end());
        const auto corners = lab::orderCorners(points);
        // 用相对两边的较长边估算尺寸；未提供手册的真实物理尺寸。
        // Estimate dimensions from opposite sides; the physical cover size is unknown.
        const cv::Mat corrected = lab::rectify(source, corners);
        const cv::Mat marked = lab::markCorners(source, corners);
        lab::save("01_blue_mask.png", mask);
        lab::save("02_corners.png", marked);
        lab::save("03_corrected.png", corrected);
        std::ofstream report("geometry.csv");
        if (!report) throw std::runtime_error("无法保存角点 / Cannot save geometry.csv");
        report << "corner,x,y\n";
        for (int i = 0; i < 4; ++i) report << i + 1 << ',' << corners[i].x << ',' << corners[i].y << '\n';
        std::cout << "lab2-4 手册倾斜与透视矫正 / Manual deskewing and perspective rectification\n"
                  << "输出尺寸 / Output size: " << corrected.cols << " x " << corrected.rows
                  << "\n结果 / Result: 03_corrected.png\n";
        if (display) {
            lab::show("lab2-4 | Detected corners", marked);
            lab::show("lab2-4 | Rectified manual", corrected);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
