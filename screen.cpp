#include "main.h"
/*
* screen.cpp implements a simple screen that preforms very well.
* The screen class can display the results to stdout, It is the screen of the porgram.
* 
* "\xe2\x96\x84" is the unicode character for a half-solid block,
* which it's foreground can be used as a pixel in odd rows,
* and it's background can be used as a pixel in even rows.
* 
* Setting foreground RGB, use \033[38;2;R;G;Bm.
* Setting background RGB, use \033[48;2;R;G;Bm.
* Reset colors, use \033[0m.
*/

Screen::Screen(short w, short h) : width(w), height(h) {
	LA::Vec2D position{};
	LA::Vec3D color{};
	pixels.reserve(static_cast<size_t>(w) * h);
	const size_t rowCount = static_cast<size_t>((h + 1) / 2);
	frameBuffer.reserve(3 + rowCount * (static_cast<size_t>(w) * 43 + 9));
	for (int index = 0; index < w * h; index++) {
		pixels.emplace_back(position, color);
	}
}
void Screen::set_screen(const std::vector<Pixel>& p) {
	if (p.size() != pixels.size()) {
		return;
	}
	pixels = p;
}
void Screen::display() {
	this->show();
}
void Screen::show() {
	frameBuffer.clear();
	// Move the cursor to the home position before drawing the next frame.
	frameBuffer.append("\033[H");
	auto appendComponent = [this](byte value) {
		char digits[3];
		const auto result = std::to_chars(digits, digits + sizeof(digits), static_cast<unsigned int>(value));
		frameBuffer.append(digits, static_cast<size_t>(result.ptr - digits));
	};
	// Append an ANSI true-color sequence using the supplied foreground/background prefix.
	auto appendColor = [this, &appendComponent](const Pixel& pixel, const char* prefix) {
		frameBuffer.append(prefix);
		appendComponent(pixel.r);
		frameBuffer.push_back(';');
		appendComponent(pixel.g);
		frameBuffer.push_back(';');
		appendComponent(pixel.b);
		frameBuffer.push_back('m');
	};
	for (int y = 0; y < height; y += 2) {
		frameBuffer.append("\033[2K");
		for (int x = 0; x < width; x++) {
			// The lower-half block uses its background for the upper pixel and foreground for the lower one.
			const Pixel& upper = pixels[y * width + x];
			const Pixel& lower = y + 1 < height ? pixels[(y + 1) * width + x] : upper;
			appendColor(upper, "\033[48;2;");
			appendColor(lower, "\033[38;2;");
			frameBuffer.append("\xe2\x96\x84");
		}
		frameBuffer.append("\033[0m\n");
	}
	// Write the completed frame in one batch, then flush it to the terminal.
	std::cout.write(frameBuffer.data(), static_cast<std::streamsize>(frameBuffer.size()));
	std::cout.flush();
}

Pixel::Pixel(const LA::Vec2D& p, const LA::Vec3D& c){
	x = p.x;
	y = p.y;
	r = c.x;
	g = c.y;
	b = c.z;
}
