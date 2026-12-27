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
}  // namespace

int main( int argc, char* const* argv )
try
{
	if ( argc > 2 )
		throw std::runtime_error( "Usage: face-detection [video]" );

	cv::VideoCapture camera;
	if ( argc == 2 )
	{
		if ( !camera.open( argv[ 1 ] ) )
			throw std::runtime_error( "Could not open video file" );
	}
	else if ( !camera.open( 0 ) )
	{
		throw std::runtime_error( "Could not open the default camera" );
	}

	fd::App app{ modelPath( argv[ 0 ] ) };
	app.run( camera );
}
catch ( const std::exception& error )
{
	std::cerr << "Face detection: " << error.what() << '\n';
	return EXIT_FAILURE;
}
