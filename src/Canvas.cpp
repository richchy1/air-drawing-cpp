//
// Created by Abdulaziz Valijonov on 05/06/26.
//

#include "../include/Canvas.hpp"
#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <Canvas.hpp>

Canvas::Canvas(int width, int height) {
    layer_ = cv::Mat::zeros(height, width, CV_8UC3);
    colors_.push_back(cv::Scalar(0, 0, 255));    // red
    colors_.push_back(cv::Scalar(0, 255, 0));    // green
    colors_.push_back(cv::Scalar(255, 0, 0));    // blue
    colors_.push_back(cv::Scalar(0, 255, 255));  // yellow
    colors_.push_back(cv::Scalar(255, 0, 255));  // magenta
    colors_.push_back(cv::Scalar(255, 255, 0));  // cyan
    colors_.push_back(cv::Scalar(255, 255, 255));// white
    colorIdx_ = 0;
    brushSize_ = 8;
    isFirstPoint_ = true;
}

void Canvas::drawLine(cv::Point from, cv::Point to) {
    cv::line(layer_, from, to, colors_[colorIdx_], brushSize_, cv::LINE_AA);
}

void Canvas::addPoint(cv::Point p) {
    if (isFirstPoint_) {
        prevPoint_ = p;
        isFirstPoint_ = false;
    }else {
        drawLine(prevPoint_, p);
        prevPoint_ = p;
    }
}

void Canvas::clear() {
    layer_.setTo(cv::Scalar(0, 0, 0));
    isFirstPoint_ = true;
}

void Canvas::nextColor() {
    colorIdx_ = (colorIdx_ + 1) % colors_.size();
}

cv::Mat Canvas::composite(const cv::Mat &frame) {
    cv::Mat dst;
    cv::addWeighted(frame, 0.7, layer_, 1.0, 0, dst);
    return dst;
}

std::string Canvas::colorName() {
    return colorNames_[colorIdx_];
}

void Canvas::resetStroke() {
    isFirstPoint_ = true;
}






