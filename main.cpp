/*
* This file contains the program entry point.
* And ... Somtimes with a little bit of tests.
* It is not a finnished project, DO NOT USE!
*/
#include "ray_trace.h"

struct Config {
	unsigned short w;
	unsigned short h;

	unsigned short f;

	LA::Vec3D c1;
	LA::Vec3D c2;
	LA::Vec3D c3;
};

static std::ifstream open_file(const std::string& str) {
	std::ifstream file;
	file.open(str, std::ios::binary);
	if (!file.is_open()) {
		std::cerr << "file error.\n";
		exit(-1);
	}
	return std::move(file);
}
static Config get_config(const std::ifstream& file) {
	Config config{};
	bool hasWidth = false;
	bool hasHeight = false;
	bool hasFrames = false;
	bool hasC1 = false;
	bool hasC2 = false;
	bool hasC3 = false;

	auto trim = [](const std::string& value) {
		const auto first = value.find_first_not_of(" \t\r\n");
		if (first == std::string::npos) return std::string{};
		const auto last = value.find_last_not_of(" \t\r\n");
		return value.substr(first, last - first + 1);
		};
	auto parseShort = [](const std::string& value, const std::string& name) {
		int parsed = 0;
		const auto result = std::from_chars(value.data(), value.data() + value.size(), parsed);
		if (result.ec != std::errc{} || result.ptr != value.data() + value.size() ||
			parsed < 0 || parsed >(std::numeric_limits<short>::max)()) {
			throw std::runtime_error("invalid value for " + name + ": " + value);
		}
		return static_cast<short>(parsed);
		};
	auto parseColor = [](const std::string& value, const std::string& name) {
		if (value.size() != 7 || value[0] != '#') {
			throw std::runtime_error("invalid color for " + name + ": " + value);
		}
		int channels[3]{};
		for (int i = 0; i < 3; ++i) {
			const char* start = value.data() + 1 + i * 2;
			const auto result = std::from_chars(start, start + 2, channels[i], 16);
			if (result.ec != std::errc{} || result.ptr != start + 2) {
				throw std::runtime_error("invalid color for " + name + ": " + value);
			}
		}
		return LA::Vec3D{ static_cast<double>(channels[0]), static_cast<double>(channels[1]), static_cast<double>(channels[2]) };
		};

	std::string contents{ std::istreambuf_iterator<char>(file.rdbuf()), std::istreambuf_iterator<char>() };
	std::istringstream input(contents);
	std::string line;
	int lineNumber = 0;
	while (std::getline(input, line)) {
		++lineNumber;
		line = trim(line);
		if (line.empty()) continue;

		const auto separator = line.find(':');
		if (separator == std::string::npos) {
			throw std::runtime_error("invalid config line " + std::to_string(lineNumber));
		}
		std::string name = trim(line.substr(0, separator));
		const std::string value = trim(line.substr(separator + 1));
		for (char& character : name) {
			if (character >= 'a' && character <= 'z') character -= 'a' - 'A';
		}

		if (name == "WIDTH" && !hasWidth) {
			config.w = parseShort(value, name);
			hasWidth = true;
		}
		else if (name == "HEIGHT" && !hasHeight) {
			config.h = parseShort(value, name);
			hasHeight = true;
		}
		else if (name == "F" && !hasFrames) {
			config.f = parseShort(value, name);
			hasFrames = true;
		}
		else if (name == "C1" && !hasC1) {
			config.c1 = parseColor(value, name);
			hasC1 = true;
		}
		else if (name == "C2" && !hasC2) {
			config.c2 = parseColor(value, name);
			hasC2 = true;
		}
		else if (name == "C3" && !hasC3) {
			config.c3 = parseColor(value, name);
			hasC3 = true;
		}
		else {
			throw std::runtime_error("unknown or duplicate config key on line " + std::to_string(lineNumber) + ": " + name);
		}
	}

	if (!hasWidth || !hasHeight || !hasFrames || !hasC1 || !hasC2 || !hasC3) {
		throw std::runtime_error("config is missing one or more required values");
	}
	return config;
}

int main(int argc, char* argv[]) {
	auto config = get_config(open_file("test.txt"));

	// perpare the console
	SetConsoleOutputCP(CP_UTF8);
	// init the display
	const unsigned short width = config.w;
	const unsigned short height = config.h;
	Screen screen{ width, height };
	std::vector<Pixel> frame(static_cast<std::size_t>(width * height));

	// --------test--------
	// this is a test about the screen
	system("cls");
	srand(time(nullptr) % 6767);

	LA::Vec2D A{ 0, height / 2 - 1 };
	LA::Vec2D B{ (A.x * cos(2 * PI / 3) - A.y * sin(2 * PI / 3)), (A.y * cos(2 * PI / 3) + A.x * sin(2 * PI / 3)) };
	LA::Vec2D C{ (A.x * cos(4 * PI / 3) - A.y * sin(4 * PI / 3)), (A.y * cos(4 * PI / 3) + A.x * sin(4 * PI / 3)) };

	double w1 = 0.0f,
		w2 = 0.0f,
		w3 = 0.0f;

	LA::Vec3D C1 = config.c1,
		C2 = config.c2,
		C3 = config.c3;

	LA::Vec2D point{ 0,0 };
	LA::Vec3D colour{ 0,0,0 };

	double theta = 0.0625;
	for (int f = 0;f < config.f;f++) {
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
	// --------test--------
	return 0;
}
