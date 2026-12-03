#pragma once

#include <opencv2/opencv.hpp>
#if CV_VERSION_MAJOR >= 5
#include <opencv2/geometry/2d.hpp>
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab {

inline cv::Mat read(const std::string& path) {
    cv::Mat image = cv::imread(path);
    if (image.empty()) throw std::runtime_error("无法读取图片 / Cannot read image: " + path);
    return image;
}

inline void save(const std::string& path, const cv::Mat& image) {
    if (!cv::imwrite(path, image))
        throw std::runtime_error("无法保存图片 / Cannot save image: " + path);
}

inline bool showRequested(int argc, char** argv) {
    if (argc == 1) return false;
    if (argc == 2 && std::string(argv[1]) == "--show") return true;
    throw std::runtime_error("用法 / Usage: ./opencv_demo.out [--show]");
}

inline void show(const std::string& title, const cv::Mat& image) {
    cv::namedWindow(title, cv::WINDOW_NORMAL);
    cv::imshow(title, image);
    cv::resizeWindow(title, std::min(image.cols, 900), std::min(image.rows, 850));
}

// 课件截图保留为输入；只分析图像窗口，修复黄色人工标注。
// Keep the original slide; analyze its image viewport after removing yellow overlays.
inline cv::Mat prepareScreenshot(const std::string& path, const cv::Rect& roi) {
    const cv::Mat screenshot = read(path);
    if ((roi & cv::Rect(0, 0, screenshot.cols, screenshot.rows)) != roi)
        throw std::runtime_error("截图尺寸不匹配 / Unexpected screenshot dimensions");
    const cv::Mat source = screenshot(roi).clone();
    cv::Mat hsv, mask, cleaned;
    cv::cvtColor(source, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, cv::Scalar(18, 70, 100), cv::Scalar(45, 255, 255), mask);
    cv::dilate(mask, mask, cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5)));
    cv::inpaint(source, mask, cleaned, 3.0, cv::INPAINT_TELEA);
    save("01_source.png", source);
    save("02_annotation_mask.png", mask);
    save("03_cleaned.png", cleaned);
    return cleaned;
}

// 角点按左上、右上、右下、左下排序。先绕质心排序，避免和/差法重复选角点。
// Sort cyclically around the centroid, then start at the top-left corner.
inline std::array<cv::Point2f, 4> orderCorners(std::vector<cv::Point2f> points) {
    if (points.size() != 4) throw std::runtime_error("需要四个角点 / Four corners required");
    cv::Point2f center(0, 0);
    for (const auto& p : points) center += p;
    center *= 0.25f;
    std::sort(points.begin(), points.end(), [center](const auto& a, const auto& b) {
        return std::atan2(a.y - center.y, a.x - center.x) <
               std::atan2(b.y - center.y, b.x - center.x);
    });
    const auto first = std::min_element(points.begin(), points.end(), [](const auto& a, const auto& b) {
        return a.x + a.y < b.x + b.y;
    });
    std::rotate(points.begin(), first, points.end());
    return {points[0], points[1], points[2], points[3]};
}

inline cv::Mat rectify(const cv::Mat& source, const std::array<cv::Point2f, 4>& corners,
                       cv::Size size = {}) {
    if (size.empty()) {
        size.width = cvRound(std::max(cv::norm(corners[1] - corners[0]),
                                     cv::norm(corners[2] - corners[3])));
        size.height = cvRound(std::max(cv::norm(corners[3] - corners[0]),
                                      cv::norm(corners[2] - corners[1])));
    }
    if (size.width < 2 || size.height < 2)
        throw std::runtime_error("矫正尺寸无效 / Invalid rectified dimensions");
    const std::array<cv::Point2f, 4> target{{{0, 0}, {float(size.width - 1), 0},
        {float(size.width - 1), float(size.height - 1)}, {0, float(size.height - 1)}}};
    cv::Mat result;
    cv::warpPerspective(source, result, cv::getPerspectiveTransform(corners.data(), target.data()),
                        size, cv::INTER_CUBIC, cv::BORDER_REPLICATE);
    return result;
}

inline cv::Mat markCorners(const cv::Mat& source, const std::array<cv::Point2f, 4>& corners) {
    cv::Mat result = source.clone();
    for (int i = 0; i < 4; ++i) {
        cv::line(result, corners[i], corners[(i + 1) % 4], cv::Scalar(0, 255, 255), 3, cv::LINE_AA);
        cv::circle(result, corners[i], 6, cv::Scalar(0, 0, 255), cv::FILLED);
        cv::putText(result, std::to_string(i + 1), corners[i] + cv::Point2f(10, 20),
                    cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 0, 255), 2);
    }
    return result;
}

}  // namespace lab
