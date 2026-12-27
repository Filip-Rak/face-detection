#pragma once

#include <filesystem>
#include <opencv2/videoio.hpp>

namespace fd
{
std::filesystem::path modelPath( const std::filesystem::path& executable );

cv::VideoCapture loadVideo( int argc, char* const* argv );
}  // namespace fd