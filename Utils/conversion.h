#pragma once
#include "SFML/Graphics.hpp"
#include "Color.h"
#include "Vec.h"

namespace Conversion {
	inline sf::Vector2f ToSFVec2(const Vec2& vec) {
		return sf::Vector2f(vec.x, vec.y);
	}
	inline sf::Color ToSFColor(const Color& color) {
		return sf::Color(static_cast<int>(color.r * 255), static_cast<int>(color.g * 255), static_cast<int>(color.b * 255), static_cast<int>(color.a * 255));
	}
}

