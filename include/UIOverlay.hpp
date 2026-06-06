#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

#include "Button.hpp"

class UIOverlay {
public:
    UIOverlay();
    void addButton(const std::string& label,
                   int x, int y, int w, int h);
    void update(const cv::Point& fingertip,
                bool isPinching,
                float deltaTime);
    void draw(cv::Mat& frame);
    std::string getSelectedLabel();
private:
    std::vector<Button> buttons_;
    std::string selectedLabel_;
};