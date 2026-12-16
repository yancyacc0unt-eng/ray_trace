/*
* This file contains the program entry point.
* And ... Somtimes with a little bit of tests.
* It is not a finnished project, DO NOT USE!
*/
#include "main.h"

static bool intersect(const Ray& line, const Sphere& ball, HitInfo& result) {
	// calculate abc
	double a = LA::dot(line.getDirection(), line.getDirection());
	double b = LA::dot((2 * line.getDirection()), (line.getOrigin() - ball.getCenter()));
	double _ = (line.getOrigin() - ball.getCenter()).length();
	double c = _ * _ - ball.getRadius() * ball.getRadius();
	double delta = b * b - 4.0f * a * c;
	if (a == 0) return false;
	// get the root
	HitInfo hit{};
	auto set = [&](double d) {
		result.distance = d;
		result.hitPoint = line.at(d);
		result.normal = (result.hitPoint - ball.getCenter()) / ball.getRadius();
	};
	if (delta > 0) {}
	else return false;
	double t1 = (-b + std::sqrt(delta)) / (2.0f * a);
	double t2 = (-b - std::sqrt(delta)) / (2.0f * a);
	// get the neerest meeting point
	if (t1 >= 0 && t2 >= 0) {
		set(min(t1, t2));
		return true;
	}
	else if (t1 >= 0) {
		set(t1);
		return true;
	}
	else if (t2 >= 0) {
		set(t2);
		return true;
	}
	else {
		return false;
	}
}

int main(int argc, char* argv[]) {
	for (int i = 0;i < 256;i++) {
		std::cout << '|';
		Sleep(50);
		std::cout << "\b/";
		Sleep(50);
		std::cout << "\b-";
		Sleep(50);
		std::cout << "\b\\";
		Sleep(50);
		std::cout << "\b|";
		Sleep(50);
		std::cout << "\b/";
		Sleep(50);
		std::cout << "\b-";
		Sleep(50);
		std::cout << "\b\\";
		Sleep(50);
		std::cout << '\b';
	}return 0;
	// perpare the dispay
	SetConsoleOutputCP(CP_UTF8);
	// init the display
	constexpr short width = 256;
	constexpr short height = 144;
	Screen screen(width, height);
	std::vector<Pixel> frame;
	// A test about calculating the meeting point of a Ray and aSphere
	//* --------test--------
	double x, y, z, r;
	std::cout << "ball    x:    y:    z:    r:\n";
	std::cin >> x >> y >> z >> r;
	LA::vector3D p(x, y, z);
	Sphere ball(p, r);

	std::cout << "ray     x:    y:    z:    \nfacing  x:    y:    z:    \n";
	std::cin >> x >> y >> z;
	LA::vector3D o(x, y, z);
	std::cin >> x >> y >> z;
	LA::vector3D d(x, y, z);
	Ray line(o, d);

	HitInfo result{};
	if (intersect(line, ball, result)) {
		std::cout << "meeting point:\nx:    y:    z:\n"
			<< result.hitPoint.x << " "
			<< result.hitPoint.y << " "
			<< result.hitPoint.z << " \n";
		std::cout << "normal vector:\nx:    y:    z:\n"
			<< result.normal.x << " "
			<< result.normal.y << " "
			<< result.normal.z << " \n";
	}
	else {
		std::cout << "dose not meet !";
	}
	return 0;
}
// -------- class implemention --------
// will later move them to another file.
//----sphere
Sphere::Sphere(LA::vector3D& c, double r) : center(c), radius(r) {
}
LA::vector3D Sphere::getCenter() const { return center; }
double Sphere::getRadius() const { return radius; }
//----ray
Ray::Ray(LA::vector3D& o, LA::vector3D& d) : origin(o), direction(d) {
}
LA::vector3D Ray::at(double time) const {
	return origin + time * direction;
}
LA::vector3D Ray::getOrigin() const { return origin; }
LA::vector3D Ray::getDirection() const { return direction; }
//----hitinfo
HitInfo::HitInfo(LA::vector3D& p, LA::vector3D& n, double& d) : hitPoint(p), normal(n), distance(d) {}
