#pragma once
#include "..\\Utils\Vec.h"
#include "..\\Utils\Color.h"
#include <vector>
#include <array>
#include <string>

class Sprite
{
public:
	Sprite(const std::string& fileName, const uint32_t nColumns = 1, const uint32_t nRows =1);
	~Sprite() = default; 

	void Update(const float dt);
	void Draw() const;

	void setPosition(const Vec2& position) { m_position = position; }
	Vec2 getPosition() const { return m_position; }

	void setAngle(const float angle) { m_angle = angle; }
	float getAngle() const { return m_angle; }

	void SetScale(const Vec2& scale) { m_scale = scale; }
	void SetScale(const float scale) { m_scale = Vec2(scale, scale); }
	Vec2 GetScale() const { return m_scale; }

	void SetFrame(const uint32_t frame);
	void SetAnimation(const int id);
	void SetAnimation(const int id, const bool playFromBeginning);

	Vec2 GetSize() const { return m_size; }
	float GetWidth() const { return m_size.x; }
	float GetHeight() const { return m_size.y; }

	void SetColor(const Color& color) { m_color = color; }
	Color GetColor() const { return m_color; }

	void CreateAnimation(const uint32_t id, const float speed, const std::vector<uint32_t>& frames) {
		m_animations.emplace_back(id, speed, frames);
	}


private:
	std::string m_texture;
	
	Vec2 m_position = Vec2(0.0f, 0.0f);
	Vec2 m_scale = Vec2(1.0f, 1.0f);
	float m_angle = 0.0f;

	Vec2 m_size;
	Vec2 m_textureSize;
	std::array<Vec2, 2> m_uvs;
	uint32_t m_columns;
	uint32_t m_rows;

	uint32_t m_frame = 0;
	int m_currentAnimation = -1;
	float m_animationTime = 0.0f;

	Color m_color = Color::White();

	struct Animation
	{
		uint32_t m_id = 0;
		float m_speed = 0.0f;
		std::vector<uint32_t> m_frames;

		Animation(const uint32_t id, const float speed, const std::vector<uint32_t>& frames)
			: m_id(id), m_speed(speed), m_frames(frames) {}
	};

	std::vector<Animation> m_animations;

	void CalculateUVs();
	
	friend class App;

};

