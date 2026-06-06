#include "UIOverlay.hpp"

UIOverlay::UIOverlay() {}

void UIOverlay::addButton(const std::string& label,
                          int x, int y, int w, int h) {
    buttons_.emplace_back(cv::Rect(x, y, w, h), label);
}

void UIOverlay::update(const cv::Point& fingertip,
                       bool isPinching,
                       float deltaTime) {

    for (auto& button : buttons_) {

        bool hovered = button.bounds.contains(fingertip);

        if (hovered) {
            button.isHovered = true;
            button.hoverTime += deltaTime;

            if (isPinching) {
                for (auto& b : buttons_) b.isSelected = false;
                button.isSelected = true;
                selectedLabel_ = button.label;
            }
        }
        else {
            button.isHovered = false;
            button.hoverTime = 0.0f;
        }
    }
}

void UIOverlay::draw(cv::Mat& frame) {

    for (const auto& button : buttons_) {

        cv::Scalar color(200, 200, 200);
        if (button.isSelected) {
            color = cv::Scalar(0, 255, 0);
        }
        else if (button.isHovered) {
            color = cv::Scalar(0, 255, 255);
        }

        cv::rectangle(frame, button.bounds, color, cv::FILLED);
        cv::rectangle(frame, button.bounds, cv::Scalar(0, 0, 0), 2);

        cv::putText(frame, button.label,
            cv::Point(button.bounds.x + 10,button.bounds.y + button.bounds.height / 2 + 5),
            cv::FONT_HERSHEY_SIMPLEX,
            0.6,
            cv::Scalar(0, 0, 0),
            2
        );
    }
}

std::string UIOverlay::getSelectedLabel() {

    std::string result = selectedLabel_;
    selectedLabel_.clear();

    return result;
}