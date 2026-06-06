#pragma once
#include <opencv2/opencv.hpp>
#include <vector>
#include <cstdio>

struct Point2 {
    int x, y;
};

class HandTracker {
public:
    bool loadModel(const std::string& pythonScript);
    std::vector<Point2> detect(const cv::Mat& frame);
    ~HandTracker();

private:
    FILE* pipeIn_  = nullptr;  // C++ writes to Python (stdin)
    FILE* pipeOut_ = nullptr;  // C++ reads from Python (stdout)
    int   childPid_ = -1;

    void sendFrame(const cv::Mat& frame);
    std::vector<Point2> readLandmarks();
};