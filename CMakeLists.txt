cmake_minimum_required(VERSION 3.20)
project(AirDrawing)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

include_directories(
        ${OpenCV_INCLUDE_DIRS}
        ${CMAKE_SOURCE_DIR}/include
)

add_executable(
        AirDrawing
        src/main.cpp
        src/Camera.cpp
        include/Camera.hpp
        src/HandTracker.cpp
        include/HandTracker.hpp
        src/Canvas.cpp
        include/Canvas.hpp
        src/GestureDetector.cpp
        include/GestureDetector.hpp
        src/Application.cpp
        include/Application.hpp
        include/Button.hpp
        src/UIOverlay.cpp
        include/UIOverlay.hpp
)

target_link_libraries(
        AirDrawing
        ${OpenCV_LIBS}
)