#pragma once

#include <opencv2/videoio.hpp>

#include "App.hpp"

namespace fd
{
fd::App::Args parseCli( int argc, char* const* argv );
}  // namespace fd