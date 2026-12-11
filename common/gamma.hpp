#pragma once

#include <opencv2/core.hpp>

#include <cmath>

namespace lab {

inline uchar gammaIntensity(int intensity, double gamma) {
    const double normalized = intensity / 255.0;
    return cv::saturate_cast<uchar>(255.0 * std::pow(normalized, gamma));
}

inline cv::Mat gammaTable(double gamma) {
    cv::Mat table(1, 256, CV_8UC1);
    for (int i = 0; i < table.cols; ++i)
        table.at<uchar>(0, i) = gammaIntensity(i, gamma);
    return table;
}

}  // namespace lab
