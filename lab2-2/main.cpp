#include "../common/vision_utils.hpp"

#include <fstream>

int main(int argc, char** argv) {
    try {
        const bool display = lab::showRequested(argc, argv);
        const cv::Mat source = lab::prepareScreenshot("3912.png", cv::Rect(1119, 372, 752, 562));
        cv::Mat gray, smooth, edges;
        cv::cvtColor(source, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, smooth, cv::Size(5, 5), 1.2);
        cv::Canny(smooth, edges, 40, 100);
        std::vector<cv::Vec2f> candidates;
        cv::HoughLines(edges, candidates, 1, CV_PI / 720, 85);

        // 由工件轮廓估计长轴，只选择平行于长轴且位于两侧的霍夫直线。
        // Estimate the major axis from the foreground contour; select its two outer Hough edges.
        cv::Mat mask;
        cv::threshold(smooth, mask, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
        if (contours.empty()) throw std::runtime_error("未找到工件 / No workpiece found");
        const auto largest = std::max_element(contours.begin(), contours.end(), [](const auto& a, const auto& b) {
            return cv::contourArea(a) < cv::contourArea(b);
        });
        const cv::RotatedRect box = cv::minAreaRect(*largest);
        double axis = box.angle * CV_PI / 180;
        if (box.size.width < box.size.height) axis += CV_PI / 2;
        const cv::Point2f normal(-std::sin(axis), std::cos(axis));
        const double halfWidth = std::min(box.size.width, box.size.height) / 2;
        std::array<cv::Vec2f, 2> selected{};
        std::array<double, 2> scores{{1e9, 1e9}};
        for (const auto& line : candidates) {
            const cv::Point2f n(std::cos(line[1]), std::sin(line[1]));
            const double alignment = n.dot(normal);
            if (std::abs(alignment) < std::cos(5 * CV_PI / 180)) continue;
            const double offset = (line[0] - n.dot(box.center)) / alignment;
            const int side = offset < 0 ? 0 : 1;
            const double score = std::abs(std::abs(offset) - halfWidth);
            if (score < 10 && score < scores[side]) {
                scores[side] = score;
                selected[side] = line;
            }
        }
        if (scores[0] == 1e9 || scores[1] == 1e9)
            throw std::runtime_error("未找到两条长边 / Could not detect both long edges");

        cv::Mat result = source.clone();
        std::ofstream csv("long_edges.csv");
        if (!csv) throw std::runtime_error("无法保存长边 / Cannot save long_edges.csv");
        csv << "rho_px,theta_deg,line_angle_deg\n";
        for (const auto& line : selected) {
            const double a = std::cos(line[1]), b = std::sin(line[1]);
            const cv::Point2d p(a * line[0], b * line[0]);
            const cv::Point2d delta(-b * 2000, a * 2000);
            cv::Point start(p + delta), end(p - delta);
            cv::clipLine(source.size(), start, end);
            cv::line(result, start, end, cv::Scalar(0, 255, 255), 2, cv::LINE_AA);
            csv << line[0] << ',' << line[1] * 180 / CV_PI << ',' << line[1] * 180 / CV_PI - 90 << '\n';
        }
        lab::save("04_canny.png", edges);
        lab::save("05_long_edges.png", result);
        std::cout << "lab2-2 Canny 与霍夫长边 / Canny and Hough long edges\n"
                  << "长边数量 / Long edges: 2\n结果 / Result: 04_canny.png, 05_long_edges.png\n";
        if (display) {
            lab::show("lab2-2 | Canny", edges);
            lab::show("lab2-2 | Hough long edges", result);
            cv::waitKey(0);
        }
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
