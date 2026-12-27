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
	struct Args
	{
		std::filesystem::path modelPath;
		cv::VideoCapture video;
	};

	explicit App( const Args& args );

	void run();

private:
	void update( cv::Mat& frame );
	void updateFps( cv::Mat& frame );
	bool handleKey( int key );

	cv::VideoCapture m_video;

	FaceDetector m_detector;
	std::size_t m_filter = 0;
	bool m_bounds        = true;
	bool m_landmarks     = false;

	struct Fps
	{
		using Clock = std::chrono::steady_clock;

		Clock::time_point start;
		bool show    = false;
		int frames   = 0;
		double value = 0;

	} m_fps;
};
}  // namespace fd
