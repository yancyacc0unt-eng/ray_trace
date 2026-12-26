#include "pch.h"
/*
* This file contains the program entry point.
* And ... Somtimes with a little bit of tests.
* It is not a finnished project, DO NOT USE!
*/
#include "ray_trace.h"

int main(int argc, char* argv[]) {
	// perpare the console
	SetConsoleOutputCP(CP_UTF8);
	// tests
	Test::spinning_triangle(128, 72);
	return 0;
}
