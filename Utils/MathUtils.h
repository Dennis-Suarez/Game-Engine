#pragma once

#include <random>
#define _USE_MATH_DEFINES
#include <math.h>
#include "Vec.h"
#include <array>

//all of the functions in here are inline to avoid them being duplicated upon being included in multiple .cpp files

namespace Math {
#pragma region Angles
	//returns a value given in radians in it's equivalent value in degrees
	inline float RadiansToDegrees(const float& rad) {
		return rad * (180.0f / static_cast<float>(M_PI));
	}

	//returns a value given in degrees in it's equivalent value in radians
	inline float DegreesToRadians(const float& deg) {
		return deg * (static_cast<float>(M_PI) / 180.0f);
	}
#pragma endregion Angles

#pragma region Interpolation
	template<typename T>
	//smoothly interpolates between two values a and b based on a percentage t
	inline T Lerp(const T& a, const T& b, const float& t) {
#pragma warning (suppress : 4244)
		return a * (1.0f - t) + b * t;
	}

	//returns the percentage t that the value v is between a and b
	inline float InverseLerp(const float& a, const float& b, const float& v) {
		return (v - a) / (b - a);
	}
#pragma endregion Interpolation

#pragma region Random
	//generates a random float between 0 and 1 with a uniform distribution
	inline float Rand01() {
		//based on: https://en.cppreference.com/w/cpp/numeric/random/uniform_real_distribution 
		//these all have to be inside the function and static to avoid them being duplicated on include and on future function calls
		static std::mt19937 generator;
		static std::uniform_real_distribution<float> dis(0.0f, 1.0f);
		static bool initialized = false;
		if (!initialized) {
			std::random_device rd;
			generator.seed(rd());
			initialized = true;
		}

		return dis(generator);
	}

	//generates a random float between a min and maximum value
	inline float RandRange(const float& min, const float& max) {
		return Lerp(min, max, Rand01());
	}

	//generates a random int between the min (inclusive) and max (exclusive) value
	inline int RandRange(const int& min, const int& max) {
		return static_cast<int>(Lerp(static_cast<float>(min), static_cast<float>(max), Rand01()));
	}
#pragma endregion Random

#pragma region Vector
	//returns the magnitude of the given vector
	inline float Magnitude(const Vec2& v) { return std::sqrtf(v.x * v.x + v.y * v.y); }

	//returns the magintude squared of the given vector
	inline float MagnitudeSquared(const Vec2& v) { return v.x * v.x + v.y * v.y; }

	//returns a new vector that is a normalized version of the given vector
	inline Vec2 Normalized(const Vec2& v) {
		const float mag = Magnitude(v);
		//check that the magnitude isn't zero or some other invalid number like infinity so we can use it in a division
		if (mag > 0) {
			return v / mag;
		}
		return v;
	}

	//makes the given non-zero vector a unit vector
	inline void Normalize(Vec2& v) {
		const float mag = Magnitude(v);
		//check that the magnitude isn't zero or some other invalid number like infinity so we can use it in a division
		if (mag > 0) {
			v /= mag;
		}
	}

	//sets the magintude of a vector
	inline void SetMagnitude(Vec2& v, float mag) {
		Normalize(v);
		v *= mag;
	}

	//limits a given vector to the specific magnitude
	inline void limit(Vec2& v, float max) {
		if (Magnitude(v) > max) SetMagnitude(v, max);
	}

	//returns the dot product of two given vectors
	inline float Dot(const Vec2& v1, const Vec2& v2) { return v1.x * v2.x + v1.y * v2.y; }

	/*returns the z component of a cross product between two given vectors, 
	* since the vectors are in 2D we can say z is zero, and thus the math says the x and y component of the 
	* resulting vector is 0, thus only having a z value, and though this can't be used directly
	* it can still have some useful information about the relative orientation
	* of the two vectors from knowing that z component of their cross vector 
	* even if the z dimension in theory doesn't exist
	*/
	inline float Cross(const Vec2& v1, const Vec2& v2) { return v1.x * v2.y - v1.y * v2.x; }

	//returns a new vector rotated around the z-axis by the angle
	inline Vec2 Rotated(const Vec2& v, const float& angle) {
		//this is just an expanded out 2D rotation matrix multiplication
		return Vec2(v.x * std::cosf(angle) - v.y * sinf(angle), v.x * sinf(angle) + v.y * cosf(angle));
	}

	//returns a new vector rotated the z-axis by the angle defined in degrees
	inline Vec2 RotatedDegrees(const Vec2& v, const float& angle) {
		return Rotated(v, DegreesToRadians(angle));
	}

	//rotates the given vector around the z-axis by the angle 
	inline void Rotate(Vec2& v, const float& angle) {
		const float x = v.x;
		const float y = v.y;
		//this is just an expanded out 2D rotation matrix multiplication
		v.x = x * std::cosf(angle) - y * sinf(angle);
		v.y = x * std::sinf(angle) + y * sinf(angle);
	}

	//rotates the given vector around the z-ais by the angle defined in degrees
	inline void RotateDegrees(Vec2& v, const float& angle) {
		Rotate(v, DegreesToRadians(angle));
	}

	//get the angle the vector is currently facing
	inline float Angle(const Vec2& v) {
		return std::atan2f(v.y, v.x);
	}

#pragma endregion Vector

#pragma region Other 
	inline bool CloseEnoughToBeEqual(const float& a, const float& b, const float& margin = 0.0001f) {
		const float difference = std::abs(a - b);
		return difference < margin;
	}

	inline bool CloseEnoughToBeEqual(const Vec2& a, const Vec2& b, const float& margin = 0.0001f) {
		return MagnitudeSquared(a - b) < (margin * margin);
	}

	template<typename T>
	inline T Clamp(const T& v, const T& min, const T& max) {
		const T value = (std::max)(v, min);
		return (std::min)(value, max);
	}

	inline std::array<Vec2, 4> CalculateBoxVertices(const Vec2& position, const float& rotation, const float& width, const float& height) {
		//for each vertex start with the center position of the box, and add each corner, with the amount moving out rotated
		const std::array<Vec2, 4> vertices = {
			position + Rotated(Vec2(-width / 2, height / 2), rotation),
			position + Rotated(Vec2(width / 2, height / 2), rotation),
			position + Rotated(Vec2(width / 2, -height / 2), rotation),
			position + Rotated(Vec2(-width / 2, -height / 2), rotation)
		};

		//return the vertices
		return vertices;
	}
#pragma endregion Other
}
