#pragma once

#include <opencv2/opencv.hpp>
#include <string>

struct Button {
    cv::Rect bounds;
    std::string label;

    bool isHovered = false;
    float hoverTime = 0.0f;
    bool isSelected = false;

    Button() = default;

    Button(const cv::Rect& rect, const std::string& text)
        : bounds(rect), label(text) {}
};