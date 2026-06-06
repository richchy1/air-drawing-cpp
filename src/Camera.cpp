#include "Camera.hpp"
#include <iostream>

bool Camera::open() {
    cap.open(0);
    if (!cap.isOpened()) {
        std::cout << "ERROR: Cannot open camera" << std::endl;
        return false;
    }
    cap.set(cv::CAP_PROP_FRAME_WIDTH,  1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
    std::cout << "Camera opened successfully" << std::endl;
    return true;
}

cv::Mat Camera::getFrame() {
    cv::Mat frame;
    if (!cap.isOpened()) {
        std::cout << "ERROR: Camera not opened" << std::endl;
        return frame;
    }
    cap >> frame;
    if (frame.empty()) {
        std::cout << "WARNING: Empty frame captured" << std::endl;
        return frame;
    }
    cv::flip(frame, frame, 1);  // mirror horizontally
    return frame;
}

void Camera::release(){
    if (cap.isOpened())
    {
        cap.release();
        std::cout << "Camera released" << std::endl;
    }
}