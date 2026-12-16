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

Screen::Screen(short screenWidth, short screenHeight) : width(screenWidth), height(screenHeight) {
	LA::Vec2D position{};
	Pixel::Color color{};
	pixels.reserve(static_cast<size_t>(screenWidth) * screenHeight);
	const size_t rowCount = static_cast<size_t>((screenHeight + 1) / 2);
	frameBuffer.reserve(3 + rowCount * (static_cast<size_t>(screenWidth) * 43 + 9));
	for (int index = 0; index < screenWidth * screenHeight; index++) {
		pixels.emplace_back(position, color);
	}
}
void Screen::set_screen(std::vector<Pixel>& pixelsToSet) {
	if (pixelsToSet.size() != pixels.size()) {
		return;
	}
	pixels = pixelsToSet;
}
void Screen::display() {
}
void Screen::show() {
	frameBuffer.clear();
	// Move the cursor to the home position before drawing the next frame.
	frameBuffer.append("\033[H");
	auto appendComponent = [this](unsigned char value) {
		char digits[3];
		const auto result = std::to_chars(digits, digits + sizeof(digits), static_cast<unsigned int>(value));
		frameBuffer.append(digits, static_cast<size_t>(result.ptr - digits));
	};
	// Append an ANSI true-color sequence using the supplied foreground/background prefix.
	auto appendColor = [this, &appendComponent](const Pixel::Color& color, const char* prefix) {
		frameBuffer.append(prefix);
		appendComponent(static_cast<unsigned char>(color.red));
		frameBuffer.push_back(';');
		appendComponent(static_cast<unsigned char>(color.green));
		frameBuffer.push_back(';');
		appendComponent(static_cast<unsigned char>(color.blue));
		frameBuffer.push_back('m');
	};
	for (int y = 0; y < height; y += 2) {
		frameBuffer.append("\033[2K");
		for (int x = 0; x < width; x++) {
			// The lower-half block uses its background for the upper pixel and foreground for the lower one.
			const Pixel& upper = pixels[y * width + x];
			const Pixel& lower = y + 1 < height ? pixels[(y + 1) * width + x] : upper;
			appendColor(upper.color, "\033[48;2;");
			appendColor(lower.color, "\033[38;2;");
			frameBuffer.append("\xe2\x96\x84");
		}
		frameBuffer.append("\033[0m\n");
	}
	// Write the completed frame in one batch, then flush it to the terminal.
	std::cout.write(frameBuffer.data(), static_cast<std::streamsize>(frameBuffer.size()));
	std::cout.flush();
}

Pixel::Pixel(LA::Vec2D& pixelPosition, Color& pixelColor) : color(pixelColor) {
	position.x = pixelPosition.x;
	position.y = pixelPosition.y;
}
