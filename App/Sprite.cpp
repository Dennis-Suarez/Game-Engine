#include "Sprite.h"
#include "app.h"

Sprite::Sprite(const std::string& fileName, const uint32_t nColumns, const uint32_t nRows)
	: m_texture(fileName), m_columns(nColumns), m_rows(nRows)
{
	App& app = App::GetApp();
	app.AddTexture(fileName);
	m_textureSize = app.GetTextureSize(fileName);
	

	CalculateUVs();
}

void Sprite::Update(const float dt)
{
	if (m_currentAnimation < 0) return;

	m_animationTime += dt;
	
	Animation& animation = m_animations[m_currentAnimation];
	float duration = animation.m_speed * static_cast<float>(animation.m_frames.size());

	if (m_animationTime > duration)
	{
		m_animationTime = fmodf(m_animationTime, duration);
	}

	uint32_t frame = static_cast<uint32_t>(m_animationTime / animation.m_speed);
	if (animation.m_frames[frame] != m_frame) SetFrame(animation.m_frames[frame]);
}

void Sprite::Draw() const
{
	App::GetApp().RenderSprite(*this);
}

void Sprite::SetFrame(const uint32_t frame)
{
	m_frame = frame;
	if (m_frame >= m_rows * m_columns) {
		m_frame = 0;
	}
	CalculateUVs();
}

void Sprite::SetAnimation(const int id)
{
	SetAnimation(id, false);
}

void Sprite::SetAnimation(const int id, const bool playFromBeginning)
{
	//if we want to play from the eginnign rest the time 
	if (playFromBeginning) {
		m_animationTime = 0.0f;
	}
	for (size_t i = 0; i < m_animations.size(); i++) {
		if (m_animations[i].m_id == id) {
			m_currentAnimation = static_cast<int>(i);
			return;
		}
	}
	m_currentAnimation = -1;
}

void Sprite::CalculateUVs()
{
	const float u = 1.0f / m_columns;
	const float v = 1.0f / m_rows;

	const uint32_t row = m_frame / m_columns;
	const uint32_t column = m_frame % m_columns;

	m_size = Vec2(m_textureSize.x * u, m_textureSize.y * v);

	//top left
	m_uvs[0] = Vec2(column * m_size.x, row * m_size.y);
	//bottom right
	m_uvs[1] = Vec2((column + 1) * m_size.x, (row + 1) * m_size.y);
}
