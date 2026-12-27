#include "App.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>

#include "ParseCli.hpp"

int main( int argc, char* const* argv )
try
{
	const auto args = fd::parseCli( argc, argv );
	fd::App app( args );
	app.run();
}
catch ( const std::exception& error )
{
	std::cerr << "face-detection error:\n" << error.what() << '\n';
	return EXIT_FAILURE;
}
