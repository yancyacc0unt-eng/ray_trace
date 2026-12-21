#include "pch.h"
#include "ray_trace.h"

// ----sphere
Sphere::Sphere(const LA::Vec3D& c, double r) : center(c), radius(r) {
}
LA::Vec3D Sphere::get_center() const { return center; }
double Sphere::get_radius() const { return radius; }
// ----ray
Ray::Ray(const LA::Vec3D& o, const LA::Vec3D& d) : origin(o), direction(d) {
}
LA::Vec3D Ray::at(double time) const {
	return origin + time * direction;
}
LA::Vec3D Ray::get_origin() const { return origin; }
LA::Vec3D Ray::get_direction() const { return direction; }
// ----hitinfo
HitInfo::HitInfo(const LA::Vec3D& p, const LA::Vec3D& n, double d) : hitPoint(p), normal(n), distance(d) {}
