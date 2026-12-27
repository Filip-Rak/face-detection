#include "App.hpp"

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <print>
#include <stdexcept>

#if __has_include( <opencv2/core/exception.hpp> )
#include <opencv2/core/exception.hpp>
#else
#include <opencv2/core.hpp>
#endif
#include <opencv2/core/mat.hpp>
#include <opencv2/core/version.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/videoio.hpp>

#include "Filters.hpp"
#include "Overlay.hpp"

namespace fd
{
namespace
{
constexpr auto title       = "Face Detection";
constexpr int windowWidth  = 1280;
constexpr int windowHeight = 720;
constexpr int escape       = 27;

void printControls()
{
	std::println( "Filters" );
	const auto options = filters::list();
	for ( std::size_t i = 0; i < options.size(); ++i )
	{
		std::println( "  [{}] {}", i, options[ i ].name );
	}

	std::println( "\nControls\n  [B] Bounding boxes and confidence\n  [L] Landmarks\n  [F] FPS\n  [Q/Esc] Quit" );
}

bool closed()
{
#if CV_VERSION_MAJOR >= 5 || ( CV_VERSION_MAJOR == 4 && CV_VERSION_MINOR >= 10 )
	if ( cv::currentUIFramework() == "WAYLAND" )
		return false;
#endif
	try
	{
		return cv::getWindowProperty( title, cv::WND_PROP_VISIBLE ) < 1;
	}
	catch ( const cv::Exception& error )
	{
		// Qt can destroy the GUI receiver before the final visibility check.
		if ( error.code == cv::Error::StsNullPtr )
			return true;
		throw;
	}
}
}  // namespace

App::App( const std::filesystem::path& model ) : m_detector( model ) {}

void App::run( cv::VideoCapture& camera )
{
	cv::Mat frame;
	if ( !camera.read( frame ) )
		throw std::runtime_error( "Could not read the first frame" );

	printControls();
	cv::namedWindow( title, cv::WINDOW_NORMAL );
	cv::resizeWindow( title, windowWidth, windowHeight );

	m_start = Clock::now();

	do
	{
		process( frame );
		cv::imshow( title, frame );

		if ( !handleKey( cv::waitKey( 1 ) ) || closed() )
			break;
	} while ( camera.read( frame ) );

	cv::destroyAllWindows();
}

void App::process( cv::Mat& frame )
{
	const auto faces  = m_detector.detect( frame );
	const auto filter = filters::list()[ m_filter ];

	for ( const auto& face : faces )
		filter.apply( frame, face );

	for ( const auto& face : faces )
	{
		if ( m_bounds )
			overlay::drawFace( frame, face );
		if ( m_landmarks )
			overlay::drawLandmarks( frame, face );
	}

	updateFps();
	if ( m_showFps )
		overlay::drawFps( frame, m_fps );
}

void App::updateFps()
{
	constexpr auto interval = std::chrono::milliseconds{ 500 };
	const auto now          = Clock::now();
	const auto elapsed      = now - m_start;
	++m_frames;
	if ( elapsed < interval )
		return;

	m_fps    = m_frames / std::chrono::duration< double >( elapsed ).count();
	m_frames = 0;
	m_start  = now;
}

bool App::handleKey( int key )
{
	if ( key >= '0' && key <= '9' )
	{
		m_filter = key - '0';
		std::println( "Filter: {}", filters::list()[ m_filter ].name );
	}

	switch ( key )
	{
	case 'b':
	case 'B': m_bounds = !m_bounds; break;
	case 'l':
	case 'L': m_landmarks = !m_landmarks; break;
	case 'f':
	case 'F': m_showFps = !m_showFps; break;
	case 'q':
	case 'Q':
	case escape: return false;
	default: break;
	}

	return true;
}
}  // namespace fd
