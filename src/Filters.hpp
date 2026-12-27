#pragma once

#include <span>
#include <string_view>

#include <opencv2/core/mat.hpp>

#include "Face.hpp"

namespace fd::filters
{
struct Filter
{
	std::string_view name;
	void ( *apply )( cv::Mat&, const Face& );
};

[[nodiscard]] std::span< const Filter > list();
}  // namespace fd::filters
