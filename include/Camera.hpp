//
// Created by Abdulaziz Valijonov on 05/06/26.
//


#pragma once

#include <opencv2/opencv.hpp>

class Camera {
public:
    ~Camera() { release(); }
    bool open();
    cv::Mat getFrame();
    void release();
private:
    cv::VideoCapture cap;
};


