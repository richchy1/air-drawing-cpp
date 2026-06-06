############# Air Drawing ##############

A real-time hand gesture drawing app built in C++ using OpenCV and MediaPipe.

## Features
- Draw in the air using your index finger pinch
- Erase strokes with erase mode
- Cycle through colors with color mode
- On-screen UI buttons controlled by hand gestures

## Tech Stack
- C++17
- OpenCV
- MediaPipe (via Python pipe)
- CMake

## Setup

### Dependencies
```bash
brew install opencv cmake
python3 -m venv venv
source venv/bin/activate
pip install mediapipe numpy opencv-python
```

### Build
```bash
mkdir build && cd build
cmake ..
make
```

### Run
```bash
./build/AirDrawing
```

## Gestures
| Gesture | Action |
|---|---|
| Pinch (thumb + index) | Draw / confirm selection |
| Open palm | Erase all |
| Hover over button + pinch | Select mode |
