#include "Filters.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <span>

#include <opencv2/core.hpp>
#include <opencv2/core/base.hpp>
#include <opencv2/core/cvdef.h>
#include <opencv2/core/fast_math.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>

#include "Face.hpp"

namespace fd::filters
{
namespace
{
template < void ( *Effect )( cv::Mat& ) >
void onFace( cv::Mat& frame, const Face& face )
{
	auto region = frame( face.bounds );
	Effect( region );
}

void blur( cv::Mat& region )
{
	const auto sigma = std::max( 1.0, region.cols / 10.0 );
	cv::GaussianBlur( region, region, {}, sigma, sigma, cv::BORDER_REPLICATE | cv::BORDER_ISOLATED );
}

void pixelate( cv::Mat& region )
{
	constexpr int blocks = 10;
	cv::Mat small;
	cv::resize( region, small, { blocks, blocks }, 0, 0, cv::INTER_AREA );
	cv::resize( small, region, region.size(), 0, 0, cv::INTER_NEAREST );
}

void grayscale( cv::Mat& region )
{
	cv::Mat gray;
	cv::cvtColor( region, gray, cv::COLOR_BGR2GRAY );
	cv::cvtColor( gray, region, cv::COLOR_GRAY2BGR );
}

void invert( cv::Mat& region )
{
	cv::bitwise_not( region, region );
}

void sepia( cv::Mat& region )
{
	const cv::Matx33f tones{ 0.131F, 0.534F, 0.272F, 0.168F, 0.686F, 0.349F, 0.189F, 0.769F, 0.393F };

	cv::transform( region, region, tones );
}

void cartoon( cv::Mat& region )
{
	cv::Mat edges;
	cv::cvtColor( region, edges, cv::COLOR_BGR2GRAY );
	cv::medianBlur( edges, edges, 5 );
	cv::adaptiveThreshold( edges, edges, 255, cv::ADAPTIVE_THRESH_MEAN_C, cv::THRESH_BINARY_INV, 9, 5 );

	cv::Mat smooth;
	cv::bilateralFilter( region, smooth, 7, 80, 80 );
	smooth.setTo( cv::Scalar::all( 0 ), edges );
	smooth.copyTo( region );
}

void thermal( cv::Mat& region )
{
	cv::Mat gray;
	cv::cvtColor( region, gray, cv::COLOR_BGR2GRAY );
	cv::applyColorMap( gray, region, cv::COLORMAP_INFERNO );
}

void blackout( cv::Mat& region )
{
	region.setTo( cv::Scalar::all( 0 ) );
}

void sunglasses( cv::Mat& frame, const Face& face )
{
	const auto axis     = face.leftEye - face.rightEye;
	const auto distance = cv::norm( axis );
	const auto angle    = std::atan2( axis.y, axis.x ) * 180.0 / CV_PI;
	const cv::Size lens{ cvRound( distance * 0.44 ), cvRound( distance * 0.31 ) };
	const cv::Scalar rim{ 32, 24, 21 };

	cv::line( frame, face.rightEye, face.leftEye, rim, std::max( 1, cvRound( distance * 0.09 ) ), cv::LINE_AA );
	for ( const auto eye : { face.rightEye, face.leftEye } )
	{
		cv::ellipse( frame, eye, lens, angle, 0, 360, rim, cv::FILLED, cv::LINE_AA );
		cv::ellipse( frame, eye, lens, angle, 205, 275, { 175, 163, 145 }, 2, cv::LINE_AA );
	}
}
}  // namespace

std::span< const Filter > list()
{
	static constexpr std::array filters{
	    Filter{ .name = "None", .apply = []( cv::Mat&, const Face& ) {} },
	    Filter{ .name = "Gaussian blur", .apply = onFace< blur > },
	    Filter{ .name = "Pixelation", .apply = onFace< pixelate > },
	    Filter{ .name = "Grayscale", .apply = onFace< grayscale > },
	    Filter{ .name = "Negative", .apply = onFace< invert > },
	    Filter{ .name = "Sepia", .apply = onFace< sepia > },
	    Filter{ .name = "Cartoon", .apply = onFace< cartoon > },
	    Filter{ .name = "Thermal", .apply = onFace< thermal > },
	    Filter{ .name = "Blackout", .apply = onFace< blackout > },
	    Filter{ .name = "Sunglasses", .apply = sunglasses },
	};

	static_assert( filters.size() == 10 );
	return filters;
}
}  // namespace fd::filters
