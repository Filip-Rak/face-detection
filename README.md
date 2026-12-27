# Face detection

A C++23 OpenCV application that detects faces in a webcam feed or video file. It draws a rectangle and the YuNet confidence score for each detection. The selected filter applies to every detected face.

## Build and run

Use CMake, a C++23 compiler and standard library with `<print>`, and an OpenCV installation with DNN, HighGUI, image processing, object detection and video I/O. The Clang presets use Ninja.

```sh
cmake --preset clang-release
cmake --build build/clang-release
./build/clang-release/src/face-detection
```

For other toolchains, configure with `cmake -S . -B build/local` and build with `cmake --build build/local --config Release`. Set `OpenCV_DIR` to the directory containing `OpenCVConfig.cmake` if CMake cannot locate OpenCV.

The default input is camera 0. Pass a video path as the only argument to process a file at the speed of inference.

```sh
./build/clang-release/src/face-detection recording.mp4
```

CMake copies the bundled [YuNet model](https://github.com/opencv/opencv_zoo/tree/main/models/face_detection_yunet) and [license](resources/LICENSE) into `resources/` beside the executable. Keep that folder with the executable when moving it.

## Controls

Focus the video window to use the keyboard. The terminal prints the available filters and the current selection when it changes.

| Key | Filter | Key | Filter |
| --- | --- | --- | --- |
| 0 | None | 5 | Sepia |
| 1 | Gaussian blur | 6 | Cartoon |
| 2 | Pixelation | 7 | Thermal |
| 3 | Grayscale | 8 | Blackout |
| 4 | Negative | 9 | Sunglasses |

- **B** toggles rectangles and confidence scores.
- **L** toggles the eye, nose and mouth landmarks.
- **F** toggles the frame rate.
- **Q** or **Esc** exits.

Detection runs on the original image content before filtering. The detector scales wide frames down to 640 pixels across and maps detections back to the display resolution. The confidence threshold is 0.8. Missed detections leave faces visible, so review footage before relying on any filter for anonymization.
