/*
* screen.cpp implements a simple screen that preforms very well.
* The screen class can display the results to stdout, It is the screen of the porgram.
* 
* "\xe2\x96\x84" is the unicode of the character for a half-solid block,
* which it's foreground can be used as a pixel in odd rows,
* and it's background can be used as a pixel in even rows.
* 
* Setting the foreground RGB, use \033[38;2;R;G;Bm.
* Setting the background RGB, use \033[48;2;R;G;Bm.
* To reset, use \033[0m. To move the cursour, use \033[<n>(A)(B)(C)(D).
*/
#include "main.h"

Screen::Screen(short w, short h) : width(w), height(h), buff() {
	LA::Vec2D position{};
	LA::Vec3D color{};

	//const size_t rowCount = static_cast<size_t>((h + 1) / 2);
	//buff.reserve(14 + rowCount * (static_cast<size_t>(w) * 43 + 9));

	for (int i = 0;i < 256;++i) {
		strList[i] = std::to_string(i);
	}
}
void Screen::set_screen(const std::vector<Pixel>& p) {
	if (p.size() != width * height) { return; }
	else {
		buff.clear();
		// Move the cursor to the top-left corner.
		buff.append("\033[")
			.append(std::to_string(height) + 'A')
			.append("\033[")
			.append(std::to_string(width) + 'D');
		for (short y = 0;y < height;y++) {
			for (int x = 0; x < width; x++) {
				/* Setting foreground RGB. */
				buff.append("\033[48;2;");
				buff.append(strList[pixels[y * width + x].r])
					.append(";")
					.append(strList[pixels[y * width + x].g])
					.append(";")
					.append(strList[pixels[y * width + x].b])
					.append("m");
				/* Setting background RGB. */ y++; // switch to the next line.
				buff.append("\033[38;2;");
				buff.append(strList[pixels[y * width + x].r])
					.append(";")
					.append(strList[pixels[y * width + x].g])
					.append(";")
					.append(strList[pixels[y * width + x].b])
					.append("m");
				// place the unicode and reset the console.
				buff.append("\xe2\x96\x84\033[0m");
			}
		}
	}
}
void Screen::display() {
	std::cout.write(buff.data(), buff.size()).flush();
}
void Screen::show() {
	buff.clear();
	// Move the cursor to the home position before drawing the next frame.
	buff.append("\033[H");
	auto appendComponent = [this](byte value) {
		char digits[3];
		const auto result = std::to_chars(digits, digits + sizeof(digits), static_cast<unsigned int>(value));
		buff.append(digits, static_cast<size_t>(result.ptr - digits));
	};
	// Append an ANSI true-color sequence using the supplied foreground/background prefix.
	auto appendColor = [this, &appendComponent](const Pixel& pixel, const char* prefix) {
		buff.append(prefix);
		appendComponent(pixel.r);
		buff.push_back(';');
		appendComponent(pixel.g);
		buff.push_back(';');
		appendComponent(pixel.b);
		buff.push_back('m');
	};
	for (int y = 0; y < height; y += 2) {
		buff.append("\033[2K");
		for (int x = 0; x < width; x++) {
			// The lower-half block uses its background for the upper pixel and foreground for the lower one.
			const Pixel& upper = pixels[y * width + x];
			const Pixel& lower = y + 1 < height ? pixels[(y + 1) * width + x] : upper;
			appendColor(upper, "\033[48;2;");
			appendColor(lower, "\033[38;2;");
			buff.append("\xe2\x96\x84");
		}
		buff.append("\033[0m\n");
	}
	// Write the completed frame in one batch, then flush it to the terminal.
	std::cout.write(buff.data(), static_cast<std::streamsize>(buff.size()));
	std::cout.flush();
}

Pixel::Pixel(const LA::Vec3D& c){
	r = c.x;
	g = c.y;
	b = c.z;
}
