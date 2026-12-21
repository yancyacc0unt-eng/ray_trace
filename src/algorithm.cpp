#include "pch.h"
#include "ray_trace.h"

bool intersect(const Ray& line, const Sphere& ball, HitInfo& result) {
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
