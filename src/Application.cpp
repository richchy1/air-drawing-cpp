#include "Application.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>

Application::Application() {
    canvas_      = nullptr;
    currentMode_ = Mode::DRAW;
    lastTime_    = 0.0f;
}

Application::~Application() {
    delete canvas_;
    canvas_ = nullptr;
}

void Application::run() {
    // ── Setup ──
    if (!camera_.open()) return;
    if (!tracker_.loadModel("/Users/abdulazizvalijonov/Desktop/Projects/airDrawing/hand_tracker.py")) return;

    cv::Mat first = camera_.getFrame();
    if (first.empty()) return;
    canvas_ = new Canvas(first.cols, first.rows);

    // Add buttons along the top of the screen
    overlay_.addButton("Draw",  20,  20, 100, 40);
    overlay_.addButton("Erase", 140, 20, 100, 40);
    overlay_.addButton("Color", 260, 20, 100, 40);

    // ── Main loop ──
    while (true) {
        float now = (float)cv::getTickCount() / cv::getTickFrequency();
        float deltaTime = (lastTime_ > 0) ? (now - lastTime_) : 0.0f;
        lastTime_ = now;

        cv::Mat frame = camera_.getFrame();
        if (frame.empty()) continue;

        std::vector<Point2> landmarks = tracker_.detect(frame);

        if (!landmarks.empty()) {
            cv::Point fingertip(landmarks[8].x, landmarks[8].y);
            bool pinching = gesture_.isPinching(landmarks);

            // Update UI buttons first
            overlay_.update(fingertip, pinching, deltaTime);

            // Check if a button was just selected
            std::string selected = overlay_.getSelectedLabel();
            if      (selected == "Draw")  currentMode_ = Mode::DRAW;
            else if (selected == "Erase") currentMode_ = Mode::ERASE;
            else if (selected == "Color") currentMode_ = Mode::COLOR;

            // Apply current mode
            if (currentMode_ == Mode::DRAW) {
                if (gesture_.isDrawing(landmarks)) {
                    canvas_->addPoint(fingertip);
                } else {
                    canvas_->resetStroke();
                }
            }
            else if (currentMode_ == Mode::ERASE) {
                if (gesture_.isPinching(landmarks)) {
                    cv::circle(canvas_->getLayer(), fingertip, 30, cv::Scalar(0,0,0), -1);
                }
            }
            else if (currentMode_ == Mode::COLOR) {
                if (pinching && !wasPinching_) {
                    canvas_->nextColor();
                }
            }
            wasPinching_ = pinching;  // put this after all mode checks

            // Draw cursor dot at index fingertip
            cv::circle(frame, fingertip, 8, cv::Scalar(0, 255, 0), -1);
        }
        else {
            canvas_->resetStroke();
        }

        // Blend canvas then draw UI on top
        cv::Mat output = canvas_->composite(frame);
        overlay_.draw(output);

        // Show current mode in corner
        std::string modeLabel = (currentMode_ == Mode::DRAW)  ? "Mode: Draw"  :
                                (currentMode_ == Mode::ERASE) ? "Mode: Erase" :
                                                                 "Mode: Color";
        cv::putText(output, modeLabel,
            cv::Point(20, first.rows - 20),
            cv::FONT_HERSHEY_SIMPLEX, 0.6,
            cv::Scalar(255, 255, 255), 2);

        cv::imshow("Air Drawing", output);
        if (cv::waitKey(1) == 27) break;  // ESC to quit
    }

    camera_.release();
    cv::destroyAllWindows();
}