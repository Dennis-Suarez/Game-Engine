#pragma once

//a struct representing a colour made up of r, g, b, and a values from 0 to 1
struct Color {
	float r; 
	float g;
	float b;
	float a;

	Color() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {};
	Color(const float& r, const float& g, const float& b, const float a = 1.0f) : r(r), g(g), b(b), a(a) {};

	static Color White() { return Color(1.0f, 1.0f, 1.0f); }
	static Color Black() { return Color(0.0f, 0.0f, 0.0f); }
	static Color Red() { return Color(1.0f, 0.0f, 0.0f); }
	static Color Green() { return Color(0.0f, 1.0f, 0.0f); }
	static Color Blue() { return Color(0.0f, 0.0f, 1.0f); }
	static Color Transparent() { return Color(0.0f, 0.0f, 0.0f, 0.0f); }
};
