#ifndef MAIN_H
/*
* This project is an in-progress exploration of building a ray-tracing application.
* It currently provides foundational vector math,
* pixel andscreen abstractions, and basic triangle geometry;
* rendering and other features are still under development.
*/
#define MAIN_H

// standard libraries
#include <charconv>
#include <format>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <vector>

// third-party libraries
#include <Windows.h>

constexpr auto PI = 3.141592653589793284624633832597;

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
	Screen(const unsigned short, const unsigned short);
	void set_screen(const std::vector<Pixel>&); // Replace the screen's pixel buffer.
	void display();
	void show();
	~Screen() = default;
};

class Sphere {
private:
	LA::Vec3D center;
	double radius;
public:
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
	Ray(const LA::Vec3D&, const LA::Vec3D&);
	LA::Vec3D at(double) const;
	LA::Vec3D get_origin() const;
	LA::Vec3D get_direction() const;
	~Ray() = default;
};

class HitInfo {
public:
	LA::Vec3D hitPoint;
	LA::Vec3D normal;
	double distance;
public:
	HitInfo() = default;
	HitInfo(const LA::Vec3D&, const LA::Vec3D&, double);
	~HitInfo() = default;
};

bool intersect(const Ray&, const Sphere&, HitInfo&);

#endif // !MAIN_H