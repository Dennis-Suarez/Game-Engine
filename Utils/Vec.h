#pragma once
#include <utility>
#include <cmath>

//2 dimensional mathmatical vector
struct Vec2 {
	float x;
	float y;

	//default constructors that makes a vector with all values being 0
	Vec2() : x(0.0f), y(0.0f) {};
	//constructor that takes in an x and y value
	Vec2(float x, float y) : x(x), y(y) {}
	//constructor that takes another vector and copies it's values
	Vec2(const Vec2& other): x(other.x), y(other.y) {};
	//constructor that takes in an std::pair and copies it's values into the vector
	Vec2(const std::pair<float, float>& other) : x(other.first), y(other.second) {};
	//constructor that takes in an array of size 2 and copies it's values into the vector
	Vec2(const float(&other)[2]) : x(other[0]), y(other[0]) {};

	//these operators are all being overloaded inside of the struct because they are designed to modify the lhs 
	
	void operator+=(const Vec2& other) { x += other.x; y += other.y; }

	void operator-=(const Vec2& other) { x -= other.x; y -= other.y; }

	void operator*=(const float& factor) { x *= factor; y *= factor; }

	void operator/=(const float& denominator) { x /= denominator; y /= denominator; }

	/*having a separate assignment operator overloaded allows the compiler to avoid allocating new memory during copies
	in instances where the lvalue vec2 object already exists*/
	void operator=(const Vec2& other) { x = other.x; y = other.y; }
	void operator=(const std::pair<float, float>& other) { x = other.first; y = other.second; }
	void operator=(const float(&other)[2]) { x = other[0]; y = other[1]; }

	bool operator==(const Vec2& other) const { return x == other.x && y == other.y; }
	bool operator==(const std::pair<float, float>& other) const { return x == other.first && y == other.second; }
	bool operator==(const float(&other)[2]) const { return x == other[0] && y == other[1]; }

	bool operator!=(const Vec2& other) const { return x != other.x || y != other.y; }
	bool operator!=(const std::pair<float, float>& other) const { return x != other.first && y != other.second; }
	bool operator!=(const float(&other)[2]) const { return x != other[0] && y != other[1]; }
}; 

//these operators are all implemented outside of the class so allow more freedom in the left and right sides
//and they are all inline to avoid them being duplicated upon being included in multiple .cpp files

inline Vec2 operator+(const Vec2& lhs, const Vec2& rhs) { return Vec2(lhs.x + rhs.x, lhs.y + rhs.y); }

inline Vec2 operator-(const Vec2& lhs, const Vec2& rhs) { return Vec2(lhs.x - rhs.x, lhs.y - rhs.y); }

inline Vec2 operator*(const Vec2& v, const float& factor) { return Vec2(v.x * factor, v.y * factor); }
inline Vec2 operator*(const float& factor, const Vec2& v) { return v * factor; }

inline Vec2 operator/(const Vec2& v, const float& denominator) { return Vec2(v.x / denominator, v.y / denominator); }
