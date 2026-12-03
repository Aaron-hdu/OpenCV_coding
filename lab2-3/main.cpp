#include "../common/vision_utils.hpp"

#include <fstream>

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::read("3914.png");
        cv::Mat hsv, mask;
        cv::cvtColor(source, hsv, cv::COLOR_BGR2HSV);
        // 有色照片与白色三角留边分离，忽略最外层黑框。
        // Separate the colored photograph from white padding and the outer black border.
        cv::inRange(hsv, cv::Scalar(0, 35, 25), cv::Scalar(179, 255, 255), mask);
        cv::morphologyEx(mask, mask, cv::MORPH_CLOSE,
                         cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5)));
        cv::rectangle(mask, cv::Rect(0, 0, mask.cols, mask.rows), cv::Scalar(0), 5);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        if (contours.empty()) throw std::runtime_error("未找到照片 / No photograph found");
        const auto largest = std::max_element(contours.begin(), contours.end(), [](const auto& a, const auto& b) {
            return cv::contourArea(a) < cv::contourArea(b);
        });
        std::vector<cv::Point> hull, polygon;
        cv::convexHull(*largest, hull);
        cv::approxPolyDP(hull, polygon, 0.02 * cv::arcLength(hull, true), true);
        if (polygon.size() != 4) throw std::runtime_error("未找到四边形照片 / No quadrilateral photo found");
        std::vector<cv::Point2f> points(polygon.begin(), polygon.end());
        const auto corners = lab::orderCorners(points);
        const double angle = std::atan2(corners[1].y - corners[0].y,
                                        corners[1].x - corners[0].x) * 180 / CV_PI;
        // 输入是一张旋转的正方形照片，使用四边平均长度恢复正方形。
        // The input is a rotated square photograph; average all four sides for its size.
        double perimeter = 0;
        for (int i = 0; i < 4; ++i) perimeter += cv::norm(corners[(i + 1) % 4] - corners[i]);
        const int side = cvRound(perimeter / 4);
        const cv::Mat corrected = lab::rectify(source, corners, cv::Size(side, side));
        const cv::Mat marked = lab::markCorners(source, corners);
        lab::save("01_mask.png", mask);
        lab::save("02_corners.png", marked);
        lab::save("03_corrected.png", corrected);
        std::ofstream report("geometry.csv");
        if (!report) throw std::runtime_error("无法保存角点 / Cannot save geometry.csv");
        report << "corner,x,y\n";
        for (int i = 0; i < 4; ++i) report << i + 1 << ',' << corners[i].x << ',' << corners[i].y << '\n';
        std::cout << "lab2-3 照片倾斜矫正 / Photograph deskewing\n"
                  << "倾角 / Image tilt: " << angle << " deg\n"
                  << "输出尺寸 / Output size: " << corrected.cols << " x " << corrected.rows
                  << "\n结果 / Result: 03_corrected.png\n";
        if (display) {
            lab::show("lab2-3 | Detected corners", marked);
            lab::show("lab2-3 | Corrected photograph", corrected);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
