#include "pch.h"
#include "ray_trace.h"

namespace Test {
	// The spinning trriangle test.
	void spinning_triangle() {
		const unsigned short width = 1024;
		const unsigned short height = 576;
		Screen screen{ width, height };
		std::vector<Pixel> frame(static_cast<std::size_t>(width * height));

		system("cls");

		LA::Vec2D A{ 0, height / 2 - 1 },
			B{ (A.x * cos(2 * PI / 3) - A.y * sin(2 * PI / 3)), (A.y * cos(2 * PI / 3) + A.x * sin(2 * PI / 3)) },
			C{ (A.x * cos(4 * PI / 3) - A.y * sin(4 * PI / 3)), (A.y * cos(4 * PI / 3) + A.x * sin(4 * PI / 3)) };
		double w1 = 0.0f,
			w2 = 0.0f,
			w3 = 0.0f;
		LA::Vec3D C1 = { 255,0,0 },
			C2 = { 0,255,0 },
			C3 = { 0,0,255 };

		LA::Vec2D point{ 0,0 };
		LA::Vec3D colour{ 0,0,0 };

		const double theta = 0.015625;
		for (int f = 0;f < 16.f;f++) {
			std::fill(frame.begin(), frame.end(), LA::Vec3D{});

			A = { (A.x * cos(theta) - A.y * sin(theta)), (A.y * cos(theta) + A.x * sin(theta)) };
			B = { (B.x * cos(theta) - B.y * sin(theta)), (B.y * cos(theta) + B.x * sin(theta)) };
			C = { (C.x * cos(theta) - C.y * sin(theta)), (C.y * cos(theta) + C.x * sin(theta)) };

			short xMin = min(min(A.x, B.x), C.x),
				xMax = max(max(A.x, B.x), C.x),
				yMin = min(min(A.y, B.y), C.y),
				yMax = max(max(A.y, B.y), C.y);
			for (short y = yMin;y <= yMax;y++) {
				for (short x = xMin;x <= xMax;x++) {
					point.x = x;
					point.y = y;

					w1 = (((point.x - C.x) * (B.y - C.y)) - ((point.y - C.y) * (B.x - C.x)))
						/ (((A.x - C.x) * (B.y - C.y)) - ((A.y - C.y) * (B.x - C.x)));
					w2 = (((A.x - C.x) * (point.y - C.y)) - ((A.y - C.y) * (point.x - C.x)))
						/ (((A.x - C.x) * (B.y - C.y)) - ((A.y - C.y) * (B.x - C.x)));
					w3 = 1 - w1 - w2;

					if (w1 > 0 && w2 > 0 && w3 > 0) {
						frame[width * (height / 2 - y - 1) + (x + width / 2)] = LA::Vec3D{
							(w1 * C1 + w2 * C2 + w3 * C3).x,
							(w1 * C1 + w2 * C2 + w3 * C3).y,
							(w1 * C1 + w2 * C2 + w3 * C3).z
						};
					}
				}
			}
			screen.set_screen(frame);
			screen.display();
		}
	}
}
