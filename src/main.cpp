#include "App.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

#include "Load.hpp"

int main( int argc, char* const* argv )
try
{
	if ( argc > 2 )
		throw std::runtime_error( "Usage: face-detection [video]" );

	fd::App app( {
	    .model = fd::modelPath( argv[ 0 ] ),
	    .video = fd::loadVideo( argc, argv ),
	} );

	app.run();
}
catch ( const std::exception& error )
{
	std::cerr << "Error: " << error.what() << '\n';
	return EXIT_FAILURE;
}
