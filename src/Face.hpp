#pragma once

#include <opencv2/core/types.hpp>

namespace fd
{
struct Face
{
	cv::Rect bounds;
	float confidence;

	cv::Point2f rightEye;
	cv::Point2f leftEye;
	cv::Point2f nose;
	cv::Point2f rightMouth;
	cv::Point2f leftMouth;
};
}  // namespace fd
