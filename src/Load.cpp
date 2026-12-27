#include "Load.hpp"

namespace fd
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
cv::VideoCapture loadVideo( int argc, char* const* argv )
{
	cv::VideoCapture video;
	const auto& videoPath        = argv[ 1 ];
	constexpr auto defaultCamera = 0;

	if ( argc == 2 )
	{
		if ( !video.open( videoPath ) )
			throw std::runtime_error( "Could not open video file" );
	}
	else if ( !video.open( defaultCamera ) )
	{
		throw std::runtime_error( "Could not open the default camera" );
	}

	return video;
}
}  // namespace fd