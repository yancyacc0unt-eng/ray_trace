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
	constexpr short width = 1024/2;
	constexpr short height = 576/2;
	Screen screen{ width, height };
	std::vector<Pixel> frame{ width * height };int i = 0;
	for (srand(time(nullptr));i<64;i++) {
		// --------test--------
		// this is a test about the screen

		LA::Vec2D A{ (rand() * 101) % width - width / 2, (rand() * 101) % height - height / 2 },
			B{ (rand() * 101) % width - width / 2, (rand() * 101) % height - height / 2 },
			C{ (rand() * 101) % width - width / 2, (rand() * 101) % height - height / 2 };
		LA::Vec2D point{ 0,0 };
		double w1 = 0.0f;
		double w2 = 0.0f;
		double w3 = 0.0f;
		LA::Vec3D C1{ 255,0,0 }, C2{ 0,255,0 }, C3{ 0,0,255 };
		LA::Vec3D colour{ 0,0,0 };
		short xMin = min(min(A.x,B.x),C.x),
			xMax = max(max(A.x, B.x), C.x),
			yMin = min(min(A.y, B.y), C.y),
			yMax = max(max(A.y, B.y), C.y);

		for (short y = yMin;y <= yMax;y++) {
			for (short x = xMin;x <= xMax;x++) {
				point.x = x;
				point.y = y;

				w1 = (((point.x - C.x) * (B.y - C.y)) - ((point.y - C.y) * (B.x - C.x)))
					/
					(((A.x - C.x) * (B.y - C.y)) - ((A.y - C.y) * (B.x - C.x)));
				w2 = (((A.x - C.x) * (point.y - C.y)) - ((A.y - C.y) * (point.x - C.x)))
					/
					(((A.x - C.x) * (B.y - C.y)) - ((A.y - C.y) * (B.x - C.x)));
				w3 = 1 - w1 - w2;

				if (w1 < 0 || w2 < 0 || w3 < 0) {
					// frame[width * (height / 2 - y) + (x + width / 2)] = LA::Vec3D{ 0,0,0 };
				}
				else {
					frame[width * (height / 2 - y) + (x + width / 2)] = LA::Vec3D{
						(w1 * C1 + w2 * C2 + w3 * C3).x,
						(w1 * C1 + w2 * C2 + w3 * C3).y,
						(w1 * C1 + w2 * C2 + w3 * C3).z
					};
				}
			}
		}

		screen.set_screen(frame);
		screen.display();
		// --------test--------
	}
	return 0;
}
