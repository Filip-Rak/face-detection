#pragma once

#include "FaceDetector.hpp"

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <opencv2/videoio.hpp>

namespace fd
{
class App
{
public:
	explicit App( const std::filesystem::path& model );

	void run( cv::VideoCapture& camera );

private:
	void process( cv::Mat& frame );
	void updateFps();
	bool handleKey( int key );

	FaceDetector m_detector;
	std::size_t m_filter = 0;
	bool m_bounds        = true;
	bool m_landmarks     = false;
	bool m_showFps       = false;

	using Clock = std::chrono::steady_clock;
	Clock::time_point m_start;
	int m_frames = 0;
	double m_fps = 0;
};
}  // namespace fd
