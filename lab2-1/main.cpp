#include "../common/vision_utils.hpp"

#include <fstream>

// 概率霍夫变换保留有限线段；同一边缘的近邻重复结果只保留较长者。
// Probabilistic Hough transform returns finite segments; suppress nearby duplicates.
std::vector<cv::Vec4i> detectSegments(const cv::Mat& edges) {
    std::vector<cv::Vec4i> candidates, segments;
    cv::HoughLinesP(edges, candidates, 1, CV_PI / 180, 25, 40, 12);
    auto length = [](const cv::Vec4i& l) { return std::hypot(l[2] - l[0], l[3] - l[1]); };
    std::sort(candidates.begin(), candidates.end(), [&](const auto& a, const auto& b) {
        return length(a) > length(b);
    });
    for (const auto& line : candidates) {
        const cv::Point2d p(line[0], line[1]), q(line[2], line[3]);
        bool duplicate = false;
        for (const auto& kept : segments) {
            const cv::Point2d start(kept[0], kept[1]);
            const cv::Point2d direction = cv::Point2d(kept[2] - kept[0], kept[3] - kept[1]) / length(kept);
            const cv::Point2d unit = (q - p) / length(line);
            const double alignment = std::abs(direction.dot(unit));
            const double distance = std::abs((p - start).cross(direction));
            const double a = (p - start).dot(direction), b = (q - start).dot(direction);
            const bool overlaps = std::max(a, b) >= -12 && std::min(a, b) <= length(kept) + 12;
            if (alignment > std::cos(3 * CV_PI / 180) && distance < 5 && overlaps) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) segments.push_back(line);
    }
    return segments;
}

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::prepareScreenshot("3913.png", cv::Rect(642, 302, 790, 590));
        cv::Mat gray, smooth, edges;
        cv::cvtColor(source, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, smooth, cv::Size(5, 5), 1.2);
        cv::Canny(smooth, edges, 40, 100);
        const auto segments = detectSegments(edges);
        if (segments.empty()) throw std::runtime_error("未检测到线段 / No segments detected");
        cv::Mat result = source.clone();
        std::ofstream csv("segments.csv");
        if (!csv) throw std::runtime_error("无法保存线段 / Cannot save segments.csv");
        csv << "x1,y1,x2,y2,length_px,angle_deg\n";
        for (const auto& l : segments) {
            cv::line(result, cv::Point(l[0], l[1]), cv::Point(l[2], l[3]),
                     cv::Scalar(0, 255, 255), 2, cv::LINE_AA);
            csv << l[0] << ',' << l[1] << ',' << l[2] << ',' << l[3] << ','
                << std::hypot(l[2] - l[0], l[3] - l[1]) << ','
                << std::atan2(l[3] - l[1], l[2] - l[0]) * 180 / CV_PI << '\n';
        }
        lab::save("04_canny.png", edges);
        lab::save("05_segments.png", result);
        std::cout << "lab2-1 霍夫线段检测 / Hough segment detection\n"
                  << "线段数量 / Segments: " << segments.size() << "\n结果 / Result: 05_segments.png\n";
        if (display) {
            lab::show("lab2-1 | Canny", edges);
            lab::show("lab2-1 | Hough segments", result);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
