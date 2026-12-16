#ifndef MAIN_H
/*
* This project is an in-progress exploration of building a ray-tracing application.
* It currently provides foundational vector math,
* pixel andscreen abstractions, and basic triangle geometry;
* rendering and other features are still under development.
*/
#define MAIN_H

#include <iostream>
#include <vector>
#include <format>
#include <string>
#include <tuple>
#include <charconv>
#include <Windows.h>

// Provides vector types and common vector operations.
namespace LinearAlgebra { //math.cpp
	// Represents a vector in two-dimensional space.
	struct Vec2D {
		double x;
		double y;

		// Return the result of the corresponding vector or scalar operation.
		Vec2D operator+(const Vec2D& v) const;
		Vec2D operator-(const Vec2D& v) const;
		Vec2D operator-() const;
		Vec2D operator*(double s) const;
		Vec2D operator/(double s) const;

		// Apply the corresponding operation to this vector and return it.
		Vec2D& operator+=(const Vec2D& v);
		Vec2D& operator-=(const Vec2D& v);
		Vec2D& operator*=(double s);
		Vec2D& operator/=(double s);

		double length() const;
	};
	// Represents a vector in three-dimensional space.
	struct Vec3D {
		double x;
		double y;
		double z;

		// Return the result of the corresponding vector or scalar operation.
		Vec3D operator+(const Vec3D& v) const;
		Vec3D operator-(const Vec3D& v) const;
		Vec3D operator-() const;
		Vec3D operator*(double s) const;
		Vec3D operator/(double s) const;

		// Apply the corresponding operation to this vector and return it.
		Vec3D& operator+=(const Vec3D& v);
		Vec3D& operator-=(const Vec3D& v);
		Vec3D& operator*=(double s);
		Vec3D& operator/=(double s);

		double length() const;
	};

	// Support scalar multiplication with the scalar on the left.
	Vec2D operator*(double s, const Vec2D& v);
	Vec3D operator*(double s, const Vec3D& v);

	// Return the dot product of two vectors.
	double dot(const Vec2D& v1, const Vec2D& v2);
	double dot(const Vec3D& v1, const Vec3D& v2);

	// Return the 2D scalar cross product or the 3D vector cross product.
	double cross(const Vec2D& v1, const Vec2D& v2);
	Vec3D cross(const Vec3D& v1, const Vec3D& v2);
}
namespace LA = LinearAlgebra;

class Pixel { // screen.cpp
public:
	struct Color{
		char red;
		char green;
		char blue;
	} color{};
	struct Pos {
		short x;
		short y;
	} position{};
public:
	Pixel() = default;
	Pixel(LA::Vec2D&, Color&);
	~Pixel() = default;
};

class Screen {
private:
	short width;
	short height;
	std::vector<Pixel> pixels;
	std::string frameBuffer;
public:
	Screen(short screenWidth, short screenHeight);
	void set_screen(std::vector<Pixel>& pixelsToSet); // Replace the screen's pixel buffer.
	void display();
	void show();
	~Screen() = default;
};

class Sphere {
private:
	LA::Vec3D center;
	double radius;
public:
	Sphere(LA::Vec3D& sphereCenter, double sphereRadius);
	LA::Vec3D get_center() const;
	double get_radius() const;
	~Sphere() = default;
};

class Ray {
private:
	LA::Vec3D origin;
	LA::Vec3D direction;
public:
	Ray(LA::Vec3D& rayOrigin, LA::Vec3D& rayDirection);
	LA::Vec3D at(double time) const;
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
	HitInfo(LA::Vec3D& hitPointValue, LA::Vec3D& normalValue, double& distanceValue);
	~HitInfo() = default;
};

#endif // !MAIN_H