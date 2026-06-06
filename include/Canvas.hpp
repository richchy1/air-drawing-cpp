#pragma once
#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

class Canvas {
public:
    Canvas(int width, int height);

    void addPoint(cv::Point p);
    void drawLine(cv::Point from, cv::Point to);
    void clear();
    void resetStroke();
    void nextColor();
    cv::Mat composite(const cv::Mat& frame);
    cv::Mat& getLayer() { return layer_; }
    std::string colorName();

private:
    cv::Mat                  layer_;
    std::vector<cv::Scalar>  colors_;
    std::vector<std::string> colorNames_;
    int                      colorIdx_;
    int                      brushSize_;
    cv::Point                prevPoint_;
    bool                     isFirstPoint_;
};