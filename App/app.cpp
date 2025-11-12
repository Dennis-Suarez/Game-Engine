#include "app.h"

#include "..\\Utils\\conversion.h"

using namespace Conversion;
App::App() 
	: m_circle(1.0f), m_quad({1.0f,1.0f}), emptyTexture(), m_sprite(emptyTexture), emptyFont(), m_text(emptyFont)
{
	AddFont("Arial", ".\\assets\\Arial.TTF");
	m_text.setFont(m_fontMap.at("Arial"));
}

void App::SetupWindow(sf::Vector2u size, const std::string& windowTitle)
{
	if (!m_windowSet) {
		m_window = sf::RenderWindow(sf::VideoMode(size), windowTitle);
		m_windowSet = true;
	}
}

void App::CloseWindow()
{
	m_window.close();
}

void App::RenderCircle(const Vec2& pos, const float r, const Color& color, const float outlineSize, const Color& outlineColor)
{
	m_circle.setRadius(r);
	m_circle.setPosition(ToSFVec2(pos));
	m_circle.setFillColor(ToSFColor(color));
	m_circle.setOutlineThickness(outlineSize);
	m_circle.setOutlineColor(ToSFColor(outlineColor));

	m_window.draw(m_circle);
}

void App::RenderQuad(const Vec2& pos, const Vec2& size, const float angle, const Color& color, const float outlineSize, const Color& outlineColor)
{
	m_quad.setSize(ToSFVec2(size));
	const sf::FloatRect bounds = m_quad.getLocalBounds();
	m_quad.setOrigin(bounds.getCenter());
	m_quad.setPosition(ToSFVec2(pos));
	m_quad.setFillColor(ToSFColor(color));
	m_quad.setOutlineThickness(outlineSize);
	m_quad.setOutlineColor(ToSFColor(outlineColor));
	m_quad.setRotation(sf::radians(angle));
	

	m_window.draw(m_quad);
}

void App::RenderLine(const Vec2& pos1, const Vec2& pos2, const Color& color)
{
	m_line[0].position = ToSFVec2(pos1);
	m_line[1].position = ToSFVec2(pos2);

	m_line[0].color = ToSFColor(color);
	m_line[1].color = ToSFColor(color);

	m_window.draw(m_line.data(), 2, sf::PrimitiveType::Lines);
}

void App::RenderSprite(const Sprite& sprite)
{
	if (m_textureMap.find(sprite.m_texture) == m_textureMap.end()) {
		return;
	}
	m_sprite.setTexture(m_textureMap.at(sprite.m_texture));

	const sf::Vector2i textureSubPosition = sf::Vector2i(static_cast<int>(sprite.m_uvs[0].x), static_cast<int>(sprite.m_uvs[0].y));
	const sf::Vector2i textureSubSize = sf::Vector2i(static_cast<int>(sprite.m_uvs[1].x - sprite.m_uvs[0].x),
		static_cast<int>(sprite.m_uvs[1].y - sprite.m_uvs[0].y));
	m_sprite.setTextureRect(sf::IntRect(textureSubPosition, textureSubSize));
	
	const sf::FloatRect bounds = m_sprite.getLocalBounds();
	m_sprite.setOrigin(bounds.getCenter());

	m_sprite.setPosition(ToSFVec2(sprite.m_position));
	m_sprite.setScale(ToSFVec2(sprite.m_scale));
	m_sprite.setRotation(sf::radians(sprite.m_angle));
	m_sprite.setColor(ToSFColor(sprite.m_color));

	m_window.draw(m_sprite);
}

void App::RenderText(const std::string& text, const Vec2& position, uint32_t size, const Color& color, const float outlineSize, const Color& outlineColor, const std::string& font)
{
	m_text.setString(text);
	m_text.setPosition(ToSFVec2(position));
	m_text.setCharacterSize(size);
	m_text.setFillColor(ToSFColor(color));
	m_text.setOutlineThickness(outlineSize);
	m_text.setOutlineColor(ToSFColor(outlineColor));

	if (m_fontMap.find(font) != m_fontMap.end()) {
		m_text.setFont(m_fontMap.at(font));
	}
	m_window.draw(m_text);
}

void App::AddTexture(const std::string& filePath)
{
	if (m_textureMap.find(filePath) != m_textureMap.end()) {
		return;
	}
	
	m_textureMap[filePath] = sf::Texture(filePath);
}

Vec2 App::GetTextureSize(const std::string& filePath)
{
	sf::Vector2u size = { 0U,  0U };
	if (m_textureMap.find(filePath) != m_textureMap.end()) {
		size = m_textureMap.at(filePath).getSize();
	}
	return Vec2(static_cast<float>(size.x),static_cast<float>(size.y));
}

void App::AddFont(const std::string& name, const std::string& filePath)
{
	m_fontMap[name] = sf::Font(filePath);
}

void App::ResetTextSettings()
{
	setLetterSpacing(1.0f);
	setLineSpacing(1.0f);
	setTextStyle(TextStyle::Regular);
}

void App::setLetterSpacing(const float spacing)
{
	m_text.setLetterSpacing(spacing);
}

void App::setLineSpacing(const float spacing)
{
	m_text.setLineSpacing(spacing);
}

void App::setTextStyle(const TextStyle style)
{
	m_text.setStyle(static_cast<uint32_t>(style));
}

sf::SoundBuffer& App::GetSoundBuffer(const std::string& soundEffect)
{
	if (m_soundMap.find(soundEffect) == m_soundMap.end()) {
		m_soundMap[soundEffect] = sf::SoundBuffer(soundEffect);
	}

	return m_soundMap.at(soundEffect);

}

void App::Run()
{
	Init();

	//double check that the window has been set, if it hasn't createa  default window
	if (!m_windowSet) {
		SetupWindow({ 1024, 768 }, "GameTest");
	}

	//continue as long as teh window is open
	while (m_window.isOpen()) {
		//get the change in time since the last frame
		sf::Time elapsed = m_clock.restart();
		const float deltaTime = elapsed.asSeconds();

		//reset input maps
		Input::Reset();

		//process events
		while (const std::optional event = m_window.pollEvent()) {
			//close the window event
			if (event->is <sf::Event::Closed>()) {
				m_window.close();
			}
			if (event->is <sf::Event::FocusGained>()) {
				m_focused = true;
			}
			if (event->is <sf::Event::FocusLost>()) {
				m_focused = false;
			}
		}

		Update(deltaTime);

		//clear the screen
		m_window.clear();

		Render();

		//display the window
		m_window.display();

	}
	Shutdown();


}
