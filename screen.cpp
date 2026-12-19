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
#include "ray_trace.h"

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
		for (short y = 0;y < height;y += 2) {
			for (short x = 0; x < width; x++) {
				/* Setting foreground RGB. */
				buff.append("\033[48;2;");
				buff.append(strList[p[y * width + x].r])
					.append(";")
					.append(strList[p[y * width + x].g])
					.append(";")
					.append(strList[p[y * width + x].b])
					.append("m");
				/* Setting background RGB. */
				buff.append("\033[38;2;");
				buff.append(strList[p[(y + 1) * width + x].r])
					.append(";")
					.append(strList[p[(y + 1) * width + x].g])
					.append(";")
					.append(strList[p[(y + 1) * width + x].b])
					.append("m");
				// place the unicode and reset the console.
				buff.append("\xe2\x96\x84\033[0m");
			}
			buff.push_back('\n');
		}
	}
}
void Screen::display() {
	std::cout.write(buff.data(), buff.size()).flush();
}

Pixel::Pixel(const LA::Vec3D& c){
	r = c.x;
	g = c.y;
	b = c.z;
}
