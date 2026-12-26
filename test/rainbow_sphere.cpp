#include "pch.h"
#include "ray_trace.h"

namespace Test {
	void rainbow_sphere(const unsigned short width, const unsigned short height) {
		Screen screen{ width, height };
		std::vector<Pixel> frame(static_cast<std::size_t>(width * height));

		system("cls");

		Camera camera{ { 0,1,4 },{ 0,0,0 } };
		Sphere ball{ { 0,0,0 },2 };

		for (short y = 0;y < height;y++) {
			for (short x = 0;x < width;x++) {
				// will render a ball later.
			}
		}
	}
}
