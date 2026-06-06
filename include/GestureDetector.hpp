#pragma once
#include "HandTracker.hpp"
#include <vector>

class GestureDetector {
public:
    bool isDrawing(const std::vector<Point2>& landmarks);
    bool isErasing(const std::vector<Point2>& landmarks);
    bool isPinching(const std::vector<Point2>& landmarks) const;
    bool isClearing(const std::vector<Point2>& landmarks);
    void handleClear();
private:
    bool isFingerUp(const std::vector<Point2>& landmarks, int tipIdx, int knuckleIdx);

};