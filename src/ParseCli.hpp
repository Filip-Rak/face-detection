#pragma once

#include "App.hpp"

namespace fd
{
fd::App::Args parseCli( int argc, char* const* argv );
}  // namespace fd