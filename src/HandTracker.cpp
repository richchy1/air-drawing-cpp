#include "HandTracker.hpp"
#include <nlohmann/json.hpp>
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/wait.h>

using json = nlohmann::json;

bool HandTracker::loadModel(const std::string& pythonScript) {

    int stdinPipe[2];   // C++ → Python
    int stdoutPipe[2];  // Python → C++

    if (pipe(stdinPipe) || pipe(stdoutPipe)) {
        std::cerr << "ERROR: pipe() failed" << std::endl;
        return false;
    }

    childPid_ = fork();
    if (childPid_ < 0) {
        std::cerr << "ERROR: fork() failed" << std::endl;
        return false;
    }

    if (childPid_ == 0) {

        dup2(stdinPipe[0],  STDIN_FILENO);   // read end of stdin pipe
        dup2(stdoutPipe[1], STDOUT_FILENO);  // write end of stdout pipe

        // Close unused ends
        close(stdinPipe[1]);
        close(stdoutPipe[0]);

        // Launch venv Python with the script
        execl(
            "/Users/abdulazizvalijonov/Desktop/Projects/airDrawing/venv/bin/python3",
            "python3",
            pythonScript.c_str(),
            nullptr
        );
        // execl only returns if it failed
        std::cerr << "ERROR: execl failed" << std::endl;
        _exit(1);
    }


    close(stdinPipe[0]);
    close(stdoutPipe[1]);


    pipeIn_  = fdopen(stdinPipe[1],  "wb"); // write to Python stdin
    pipeOut_ = fdopen(stdoutPipe[0], "rb"); // read from Python stdout

    if (!pipeIn_ || !pipeOut_) {
        std::cerr << "ERROR: fdopen failed" << std::endl;
        return false;
    }

    std::cout << "Hand tracker started successfully" << std::endl;
    return true;
}

void HandTracker::sendFrame(const cv::Mat& frame) {
    uint32_t w = frame.cols;
    uint32_t h = frame.rows;
    uint32_t c = frame.channels();
    fwrite(&w, sizeof(uint32_t), 1, pipeIn_);
    fwrite(&h, sizeof(uint32_t), 1, pipeIn_);
    fwrite(&c, sizeof(uint32_t), 1, pipeIn_);

    // Send raw pixel bytes
    fwrite(frame.data, 1, w * h * c, pipeIn_);
    fflush(pipeIn_);
}

std::vector<Point2> HandTracker::readLandmarks() {
    // Read 4-byte length prefix
    uint32_t len = 0;
    if (fread(&len, sizeof(uint32_t), 1, pipeOut_) != 1) return {};
    if (len == 0 || len > 65536) return {};  // sanity check

    // Read JSON string of exactly len bytes
    std::string buf(len, '\0');
    if (fread(buf.data(), 1, len, pipeOut_) != len) return {};


    auto j = json::parse(buf, nullptr, false);
    if (j.is_discarded() || !j.is_array()) return {};

    std::vector<Point2> pts;
    pts.reserve(j.size());
    for (auto& p : j) {
        pts.push_back({ p["x"].get<int>(), p["y"].get<int>() });
    }
    return pts;
}

std::vector<Point2> HandTracker::detect(const cv::Mat& frame) {
    if (!pipeIn_ || !pipeOut_) return {};
    sendFrame(frame);
    return readLandmarks();
}

HandTracker::~HandTracker() {
    if (pipeIn_)  { fclose(pipeIn_);  pipeIn_  = nullptr; }
    if (pipeOut_) { fclose(pipeOut_); pipeOut_ = nullptr; }
    if (childPid_ > 0) {
        waitpid(childPid_, nullptr, 0);
        childPid_ = -1;
    }
}