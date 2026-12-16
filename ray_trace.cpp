/*
* This file contains the program entry point.
* And ... Somtimes with a little bit of tests.
* It is not a finnished project, DO NOT USE!
*/
#include "main.h"

static bool intersect(const Ray& line, const Sphere& ball, HitInfo& result) {
	// calculate abc
	double quadraticA = LA::dot(line.get_direction(), line.get_direction());
	double quadraticB = LA::dot((2 * line.get_direction()), (line.get_origin() - ball.get_center()));
	double originOffsetLength = (line.get_origin() - ball.get_center()).length();
	double quadraticC = originOffsetLength * originOffsetLength - ball.get_radius() * ball.get_radius();
	double discriminant = quadraticB * quadraticB - 4.0f * quadraticA * quadraticC;
	if (quadraticA == 0) return false;
	// get the root
	auto setResult = [&](double distance) {
		result.distance = distance;
		result.hitPoint = line.at(distance);
		result.normal = (result.hitPoint - ball.get_center()) / ball.get_radius();
	};
	if (discriminant > 0) {}
	else return false;
	double firstTime = (-quadraticB + std::sqrt(discriminant)) / (2.0f * quadraticA);
	double secondTime = (-quadraticB - std::sqrt(discriminant)) / (2.0f * quadraticA);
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
	// perpare the dispay
	SetConsoleOutputCP(CP_UTF8);
	// init the display
	constexpr short width = 256;
	constexpr short height = 144;
	Screen screen(width, height);
	std::vector<Pixel> frame;
	// A test about calculating the meeting point of a Ray and aSphere
	//* --------test--------
	double xValue, yValue, zValue, radius;
	std::cout << "ball    x:    y:    z:    r:\n";
	std::cin >> xValue >> yValue >> zValue >> radius;
	LA::Vec3D ballPosition(xValue, yValue, zValue);
	Sphere ball(ballPosition, radius);

	std::cout << "ray     x:    y:    z:    \nfacing  x:    y:    z:    \n";
	std::cin >> xValue >> yValue >> zValue;
	LA::Vec3D rayOrigin(xValue, yValue, zValue);
	std::cin >> xValue >> yValue >> zValue;
	LA::Vec3D rayDirection(xValue, yValue, zValue);
	Ray line(rayOrigin, rayDirection);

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
Sphere::Sphere(LA::Vec3D& sphereCenter, double sphereRadius) : center(sphereCenter), radius(sphereRadius) {
}
LA::Vec3D Sphere::get_center() const { return center; }
double Sphere::get_radius() const { return radius; }
//----ray
Ray::Ray(LA::Vec3D& rayOrigin, LA::Vec3D& rayDirection) : origin(rayOrigin), direction(rayDirection) {
}
LA::Vec3D Ray::at(double time) const {
	return origin + time * direction;
}
LA::Vec3D Ray::get_origin() const { return origin; }
LA::Vec3D Ray::get_direction() const { return direction; }
//----hitinfo
HitInfo::HitInfo(LA::Vec3D& hitPointValue, LA::Vec3D& normalValue, double& distanceValue) : hitPoint(hitPointValue), normal(normalValue), distance(distanceValue) {}
