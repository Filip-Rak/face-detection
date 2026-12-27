#include "ParseCli.hpp"

#include <stdexcept>

#include <opencv2/videoio.hpp>

namespace fd
{
fd::App::Args parseCli( int argc, char* const* argv )
{
	if ( argc == 1 || argc > 3 )
		throw std::runtime_error( "Usage: face-detection [model path] [optional video path]" );

	cv::VideoCapture video;
	constexpr auto defaultCamera = 0;

	if ( argc == 3 )
	{
		const auto& videoPath = argv[ 2 ];
		if ( !video.open( videoPath ) )
			throw std::runtime_error( "Could not open video file" );
	}
	else if ( !video.open( defaultCamera ) )
	{
		throw std::runtime_error( "Could not open the default camera" );
	}

	return {
	    .modelPath    = argv[ 1 ],
	    .videoCapture = video,
	};
}
}  // namespace fd