#include "FaceDetector.hpp"

#include <cstddef>
#include <filesystem>
#include <span>
#include <vector>

#include <opencv2/core/fast_math.hpp>
#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect/face.hpp>

#include "Face.hpp"

namespace fd
{
namespace
{
constexpr int inputWidth      = 640;
constexpr float minConfidence = 0.8F;

Face decode( std::span< const float > row, cv::Size size, float sx, float sy )
{
	const auto point = [ & ]( int index ) { return cv::Point2f{ row[ index ] * sx, row[ index + 1 ] * sy }; };
	const cv::Rect bounds{ cvRound( row[ 0 ] * sx ), cvRound( row[ 1 ] * sy ), cvRound( row[ 2 ] * sx ),
	                       cvRound( row[ 3 ] * sy ) };

	return {
	    .bounds     = bounds & cv::Rect{ {}, size },
	    .confidence = row[ 14 ],
	    .rightEye   = point( 4 ),
	    .leftEye    = point( 6 ),
	    .nose       = point( 8 ),
	    .rightMouth = point( 10 ),
	    .leftMouth  = point( 12 ),
	};
}
}  // namespace

FaceDetector::FaceDetector( const std::filesystem::path& model )
    : m_detector( cv::FaceDetectorYN::create( model.string(), "", { inputWidth, inputWidth }, minConfidence ) )
{}

std::vector< Face > FaceDetector::detect( const cv::Mat& frame )
{
	cv::Mat input = frame;
	if ( frame.cols > inputWidth )
	{
		const double scale = static_cast< double >( inputWidth ) / frame.cols;
		cv::resize( frame, input, {}, scale, scale, cv::INTER_AREA );
	}

	if ( input.size() != m_detector->getInputSize() ) m_detector->setInputSize( input.size() );

	cv::Mat rows;
	m_detector->detect( input, rows );

	const float sx = static_cast< float >( frame.cols ) / static_cast< float >( input.cols );
	const float sy = static_cast< float >( frame.rows ) / static_cast< float >( input.rows );
	std::vector< Face > faces;
	faces.reserve( rows.rows );

	for ( int i = 0; i < rows.rows; ++i )
	{
		const auto face =
		    decode( { rows.ptr< float >( i ), static_cast< std::size_t >( rows.cols ) }, frame.size(), sx, sy );
		if ( !face.bounds.empty() ) faces.push_back( face );
	}

	return faces;
}
}  // namespace fd
