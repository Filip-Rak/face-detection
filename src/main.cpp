#include "App.hpp"

#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <opencv2/videoio.hpp>
#include <stdexcept>

namespace
{
std::filesystem::path modelPath( const std::filesystem::path& executable )
{
	auto resource = std::filesystem::path{ "resources" } / MODEL_NAME;
	auto local    = executable.parent_path() / resource;
	if ( std::filesystem::exists( local ) )
		return local;
	if ( std::filesystem::exists( resource ) )
		return resource;

	throw std::runtime_error( "Missing model: " MODEL_NAME );
}

cv::VideoCapture createVideoCapture( int argc, char* const* argv )
{
	cv::VideoCapture video;

	if ( argc == 2 )
	{
		if ( !video.open( argv[ 1 ] ) )
			throw std::runtime_error( "Could not open video file" );
	}

	constexpr auto defaultCamera = 0;
	const auto isOpened          = video.open( defaultCamera );

	if ( !isOpened )
	{
		throw std::runtime_error( "Could not open the default camera" );
	}

	return video;
}
}  // namespace

int main( int argc, char* const* argv )
try
{
	if ( argc > 2 )
		throw std::runtime_error( "Usage: face-detection [video]" );

	fd::App app( { .modelPath = modelPath( argv[ 0 ] ), .video = createVideoCapture( argc, argv ) } );
	app.run();
}
catch ( const std::exception& error )
{
	std::cerr << "Error: " << error.what() << '\n';
	return EXIT_FAILURE;
}
