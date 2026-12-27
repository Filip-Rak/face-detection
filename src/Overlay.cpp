#include "Overlay.hpp"

#include <algorithm>
#include <format>
#include <string>

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>

#include "Face.hpp"

namespace fd::overlay
{
namespace
{
cv::Scalar accent()
{
	return { 178, 240, 69 };
}

cv::Scalar ink()
{
	return { 36, 27, 16 };
}

void label( cv::Mat& frame, const std::string& text, cv::Point anchor )
{
	constexpr auto font    = cv::FONT_HERSHEY_SIMPLEX;
	constexpr double scale = 0.55;
	constexpr int padding  = 5;

	int baseline    = 0;
	const auto size = cv::getTextSize( text, font, scale, 1, &baseline );
	const cv::Size box{ size.width + ( 2 * padding ), size.height + baseline + ( 2 * padding ) };

	const int x = std::clamp( anchor.x, 0, std::max( 0, frame.cols - box.width ) );
	const int y = std::max( 0, anchor.y - box.height );
	cv::rectangle( frame, cv::Rect{ { x, y }, box }, accent(), cv::FILLED );
	cv::putText( frame, text, { x + padding, y + padding + size.height }, font, scale, ink(), 1, cv::LINE_AA );
}
}  // namespace

void drawFace( cv::Mat& frame, const Face& face )
{
	cv::rectangle( frame, face.bounds, ink(), 4, cv::LINE_AA );
	cv::rectangle( frame, face.bounds, accent(), 2, cv::LINE_AA );
	label( frame, std::format( "{:.1f}%", face.confidence * 100 ), face.bounds.tl() );
}

void drawLandmarks( cv::Mat& frame, const Face& face )
{
	for ( const auto point : { face.rightEye, face.leftEye, face.nose, face.rightMouth, face.leftMouth } )
	{
		cv::circle( frame, point, 4, ink(), cv::FILLED, cv::LINE_AA );
		cv::circle( frame, point, 3, accent(), cv::FILLED, cv::LINE_AA );
	}
}

void drawFps( cv::Mat& frame, double fps )
{
	label( frame, std::format( "{:.1f} FPS", fps ), { 10, frame.rows - 10 } );
}
}  // namespace fd::overlay
