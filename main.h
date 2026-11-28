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
	struct vector2D {
		double x;
		double y;

		// Return the result of the corresponding vector or scalar operation.
		vector2D operator+(const vector2D& v) const;
		vector2D operator-(const vector2D& v) const;
		vector2D operator-() const;
		vector2D operator*(double s) const;
		vector2D operator/(double s) const;

		// Apply the corresponding operation to this vector and return it.
		vector2D& operator+=(const vector2D& v);
		vector2D& operator-=(const vector2D& v);
		vector2D& operator*=(double s);
		vector2D& operator/=(double s);

		double length() const;
	};
	// Represents a vector in three-dimensional space.
	struct vector3D {
		double x;
		double y;
		double z;

		// Return the result of the corresponding vector or scalar operation.
		vector3D operator+(const vector3D& v) const;
		vector3D operator-(const vector3D& v) const;
		vector3D operator-() const;
		vector3D operator*(double s) const;
		vector3D operator/(double s) const;

		// Apply the corresponding operation to this vector and return it.
		vector3D& operator+=(const vector3D& v);
		vector3D& operator-=(const vector3D& v);
		vector3D& operator*=(double s);
		vector3D& operator/=(double s);

		double length() const;
	};

	// Support scalar multiplication with the scalar on the left.
	vector2D operator*(double s, const vector2D& v);
	vector3D operator*(double s, const vector3D& v);

	// Return the dot product of two vectors.
	double dot(const vector2D& v1, const vector2D& v2);
	double dot(const vector3D& v1, const vector3D& v2);

	// Return the 2D scalar cross product or the 3D vector cross product.
	double cross(const vector2D& v1, const vector2D& v2);
	vector3D cross(const vector3D& v1, const vector3D& v2);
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
	Pixel(LA::vector2D&, Color&);
	~Pixel() = default;
};

class Screen {
private:
	short width;
	short height;
	std::vector<Pixel>pixels;
	std::string frameBuffer;
public:
	Screen(short, short);
	void setScreen(std::vector<Pixel>&); // Replace the screen's pixel buffer.
	void setPixle(Pixel&);               // Update one pixel in the screen buffer.
	void show();
	~Screen() = default;
};

class Sphere {
private:
	LA::vector3D center;
	double radius;
public:
	Sphere(LA::vector3D&, double);
	LA::vector3D getCenter() const;
	double getRadius() const;
	~Sphere() = default;
};

class Ray {
private:
	LA::vector3D origin;
	LA::vector3D direction;
public:
	Ray(LA::vector3D& o, LA::vector3D& d);
	LA::vector3D at(double) const;
	LA::vector3D getOrigin() const;
	LA::vector3D getDirection() const;
	~Ray() = default;
};

class HitInfo {
public:
	LA::vector3D hitPoint;
	LA::vector3D normal;
	double distance;
public:
	HitInfo() = default;
	HitInfo(LA::vector3D&, LA::vector3D&, double&);
	~HitInfo() = default;
};

#endif // !MAIN_H