#pragma once
#include "Camera.hpp"
#include "HandTracker.hpp"
#include "GestureDetector.hpp"
#include "Canvas.hpp"
#include "UIOverlay.hpp"

class Application {
public:
    Application();
    ~Application();
    void run();

private:
    Camera          camera_;
    HandTracker     tracker_;
    GestureDetector gesture_;
    Canvas*         canvas_;
    UIOverlay       overlay_;

    enum class Mode { DRAW, ERASE, COLOR };
    Mode  currentMode_;
    float lastTime_;
    bool wasPinching_ = false;
};