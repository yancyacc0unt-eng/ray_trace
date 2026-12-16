/*
* This file contains the program entry point.
* And ... Somtimes with a little bit of tests.
* It is not a finnished project, DO NOT USE!
*/
#include "main.h"

int main(int argc, char* argv[]) {
	// perpare the console
	SetConsoleOutputCP(CP_UTF8);
	// init the display
	constexpr short width = 256;
	constexpr short height = 144;
	Screen screen(width, height);
	std::vector<Pixel> frame{};

	// --------test--------
	// this is a test about the screen
	// --------test--------

	return 0;
}
