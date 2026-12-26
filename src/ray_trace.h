#ifndef RAY_TRACE_H
/*
* This project is an in-progress exploration of building a ray-tracing application.
* It currently provides foundational vector math,
* pixel andscreen abstractions, and basic triangle geometry;
* rendering and other features are still under development.
*/
#define RAY_TRACE_H

#include "pch.h"

constexpr auto PI = 3.141592653589793;

// Provides vector types and common vector operations.
namespace LinearAlgebra { //math.cpp
	// Represents a vector in two-dimensional space.
	struct Vec2D {
		double x;
		double y;

		// Return the result of the corresponding vector or scalar operation.
		Vec2D operator+(const Vec2D&) const;
		Vec2D operator-(const Vec2D&) const;
		Vec2D operator-() const;
		Vec2D operator*(double) const;
		Vec2D operator/(double) const;

		// Apply the corresponding operation to this vector and return it.
		Vec2D& operator+=(const Vec2D&);
		Vec2D& operator-=(const Vec2D&);
		Vec2D& operator*=(double);
		Vec2D& operator/=(double);

		double length() const;
	};
	// Represents a vector in three-dimensional space.
	struct Vec3D {
		double x;
		double y;
		double z;

		// Return the result of the corresponding vector or scalar operation.
		Vec3D operator+(const Vec3D&) const;
		Vec3D operator-(const Vec3D&) const;
		Vec3D operator-() const;
		Vec3D operator*(double) const;
		Vec3D operator/(double) const;

		// Apply the corresponding operation to this vector and return it.
		Vec3D& operator+=(const Vec3D&);
		Vec3D& operator-=(const Vec3D&);
		Vec3D& operator*=(double);
		Vec3D& operator/=(double);

		double length() const;
	};

	// Support scalar multiplication with the scalar on the left.
	Vec2D operator*(double, const Vec2D&);
	Vec3D operator*(double, const Vec3D&);

	// Return the dot product of two vectors.
	double dot(const Vec2D&, const Vec2D&);
	double dot(const Vec3D&, const Vec3D&);

	// Return the 2D scalar cross product or the 3D vector cross product.
	double cross(const Vec2D&, const Vec2D&);
	Vec3D cross(const Vec3D&, const Vec3D&);
}

using byte = unsigned char;
namespace LA = LinearAlgebra;

class Pixel { // screen.cpp
public:
	byte r;
	byte g;
	byte b;
public:
	Pixel() = default;
	Pixel(const LA::Vec3D&);
	~Pixel() = default;
};

class Screen {
private:
	const unsigned short width;
	const unsigned short height;
	std::string strList[256];
	std::string buff;
public:
	Screen() = default;
	Screen(const unsigned short, const unsigned short);
	void set_screen(const std::vector<Pixel>&); // Replace the screen's pixel buffer.
	void display();
	~Screen() = default;
};

class Sphere { // object.cpp
private:
	LA::Vec3D center;
	double radius;
public:
	Sphere() = default;
	Sphere(const LA::Vec3D&, double);
	LA::Vec3D get_center() const;
	double get_radius() const;
	~Sphere() = default;
};
class Ray {
private:
	LA::Vec3D origin;
	LA::Vec3D direction;
public:
	Ray() = default;
	Ray(const LA::Vec3D&, const LA::Vec3D&);
	LA::Vec3D at(double) const;
	LA::Vec3D get_origin() const;
	LA::Vec3D get_direction() const;
	~Ray() = default;
};
class Camera {
public:
	LA::Vec3D position;
	LA::Vec3D facing;
public:
	Camera() = default;
	Camera(LA::Vec3D, LA::Vec3D);
	~Camera() = default;
};
class HitInfo {
public:
	double distance;
	LA::Vec3D hitPoint;
	LA::Vec3D normal;
public:
	HitInfo() = default;
	HitInfo(const LA::Vec3D&, const LA::Vec3D&, double);
	~HitInfo() = default;
};
bool intersect(const Ray&, const Sphere&, HitInfo&); // algorithm.cpp

namespace Test {
	void spinning_triangle(const unsigned short width, const unsigned short height);
	void rainbow_sphere(const unsigned short width, const unsigned short height);
}

#endif // !RAY_TRACE_H