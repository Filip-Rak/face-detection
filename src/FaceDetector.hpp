#pragma once

#include <filesystem>
#include <vector>

#include <opencv2/objdetect/face.hpp>

#include "Face.hpp"

namespace fd
{
class FaceDetector
{
public:
	explicit FaceDetector( const std::filesystem::path& model );

	[[nodiscard]] std::vector< Face > detect( const cv::Mat& frame );

private:
	cv::Ptr< cv::FaceDetectorYN > m_detector;
};
}  // namespace fd
