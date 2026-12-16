/*
* This file contains the program entry point.
* And ... Somtimes with a little bit of tests.
* It is not a finnished project, DO NOT USE!
*/
#include "main.h"

static bool intersect(const Ray& line, const Sphere& ball, HitInfo& result) {
	// calculate abc
	double a = LA::dot(line.get_direction(), line.get_direction());
	double b = LA::dot((2 * line.get_direction()), (line.get_origin() - ball.get_center()));
	double tmpVal = (line.get_origin() - ball.get_center()).length();
	double c = tmpVal * tmpVal - ball.get_radius() * ball.get_radius();
	double delta = b * b - 4.0f * a * c;
	if (a == 0) return false;
	// get the root
	auto setResult = [&](double distance) {
		result.distance = distance;
		result.hitPoint = line.at(distance);
		result.normal = (result.hitPoint - ball.get_center()) / ball.get_radius();
	};
	if (delta > 0) {}
	else return false;
	double firstTime = (-b + std::sqrt(delta)) / (2.0f * a);
	double secondTime = (-b - std::sqrt(delta)) / (2.0f * a);
	// get the neerest meeting point
	if (firstTime >= 0 && secondTime >= 0) {
		setResult(firstTime < secondTime ? firstTime : secondTime);
		return true;
	}
	else if (firstTime >= 0) {
		setResult(firstTime);
		return true;
	}
	else if (secondTime >= 0) {
		setResult(secondTime);
		return true;
	}
	else {
		return false;
	}
}

int main(int argc, char* argv[]) {
	// perpare the console
	SetConsoleOutputCP(CP_UTF8);
	// init the display
	constexpr short width = 256;
	constexpr short height = 144;
	Screen screen(width, height);
	std::vector<Pixel> frame{};

	// --------test--------
	// this is a test about the screen
	
	// --------test--------
	return 0;
}

// -------- class implemention --------
// will later move them to another file.
//----sphere
Sphere::Sphere(const LA::Vec3D& c, double r) : center(c), radius(r) {
}
LA::Vec3D Sphere::get_center() const { return center; }
double Sphere::get_radius() const { return radius; }
//----ray
Ray::Ray(const LA::Vec3D& o, const LA::Vec3D& d) : origin(o), direction(d) {
}
LA::Vec3D Ray::at(double time) const {
	return origin + time * direction;
}
LA::Vec3D Ray::get_origin() const { return origin; }
LA::Vec3D Ray::get_direction() const { return direction; }
//----hitinfo
HitInfo::HitInfo(const LA::Vec3D& p, const LA::Vec3D& n, double d) : hitPoint(p), normal(n), distance(d) {}
