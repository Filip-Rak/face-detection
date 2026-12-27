#pragma once

#include <opencv2/core/mat.hpp>

#include "Face.hpp"

namespace fd::overlay
{
void drawFace( cv::Mat& frame, const Face& face );
void drawLandmarks( cv::Mat& frame, const Face& face );
void drawFps( cv::Mat& frame, double fps );
}  // namespace fd::overlay
