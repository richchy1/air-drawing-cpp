#include "GestureDetector.hpp"
#include "Canvas.hpp"
#include <opencv2/opencv.hpp>

bool GestureDetector::isFingerUp(const std::vector<Point2>& landmarks, int tipIdx, int knuckleIdx) {
    if (landmarks.size() < 21) return false;
    return landmarks[tipIdx].y < landmarks[knuckleIdx].y;
}

bool GestureDetector::isDrawing(const std::vector<Point2>& landmarks) {
    if (landmarks.size() < 21) return false;
    return isPinching(landmarks);
}

bool GestureDetector::isErasing(const std::vector<Point2>& landmarks) {
    if (landmarks.size() < 21) return false;
    return isFingerUp(landmarks, 8,  5)  &&
           isFingerUp(landmarks, 12, 9)  &&
           isFingerUp(landmarks, 16, 13) &&
           isFingerUp(landmarks, 20, 17);
}


bool GestureDetector::isPinching(const std::vector<Point2>& landmarks) const{
    if (landmarks.size() < 9) {
        return false;
    }
    cv::Point2f thumbTip(landmarks[4].x, landmarks[4].y);
    cv::Point2f indexTip(landmarks[8].x, landmarks[8].y);
    double distance = cv::norm(thumbTip - indexTip);
    return distance < 40.0;
}

bool GestureDetector::isClearing(const std::vector<Point2>& landmarks) {
    bool upIndex  = landmarks[8].y  < landmarks[6].y;
    bool upMiddle = landmarks[12].y < landmarks[10].y;
    bool upRing   = landmarks[16].y < landmarks[14].y;
    bool upPinky  = landmarks[20].y < landmarks[18].y;
    return upIndex && upMiddle && upRing && upPinky;
}

