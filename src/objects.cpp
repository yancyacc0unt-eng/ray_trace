#include "pch.h"
#include "ray_trace.h"

// ----sphere
Sphere::Sphere(const LA::Vec3D& c, double r) : center(c), radius(r) {}
LA::Vec3D Sphere::get_center() const { return center; }
double Sphere::get_radius() const { return radius; }
// ----ray
Ray::Ray(const LA::Vec3D& o, const LA::Vec3D& d) : origin(o), direction(d) {}
LA::Vec3D Ray::at(double time) const { return origin + time * direction; }
LA::Vec3D Ray::get_origin() const { return origin; }
LA::Vec3D Ray::get_direction() const { return direction; }
// ----camera
Camera::Camera(LA::Vec3D p, LA::Vec3D f) : position(p), facing(f) {}
// ----hitinfo
HitInfo::HitInfo(const LA::Vec3D& p, const LA::Vec3D& n, double d) : distance(d), hitPoint(p), normal(n) {}
// ----calc
bool intersect(const Ray& line, const Sphere& ball, HitInfo& result) {
	// calculate abc
	double a = LA::dot(line.get_direction(), line.get_direction());
	double b = LA::dot((2 * line.get_direction()), (line.get_origin() - ball.get_center()));
	double tmpVal = (line.get_origin() - ball.get_center()).length();
	double c = tmpVal * tmpVal - ball.get_radius() * ball.get_radius();
	double delta = b * b - 4.0f * a * c;
	// return if the equation is unsolvable
	if (a == 0) return false;
	if (delta < 0) return false;
	// get the root
	double firstTime = (-b + std::sqrt(delta)) / (2.0f * a);
	double secondTime = (-b - std::sqrt(delta)) / (2.0f * a);
	// get the neerest meeting point
	auto setResult = [&](double distance) {
		result.distance = distance;
		result.hitPoint = line.at(distance);
		result.normal = (result.hitPoint - ball.get_center()) / ball.get_radius();
		};
	if (firstTime >= 0 && secondTime >= 0) {
		setResult(firstTime < secondTime ? firstTime : secondTime);
		return true;
	}
	if (firstTime >= 0) {
		setResult(firstTime);
		return true;
	}
	if (secondTime >= 0) {
		setResult(secondTime);
		return true;
	}
	// failed
	return false;
}
