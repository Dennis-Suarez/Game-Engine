#pragma once

#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include <array>
#include "..\\Utils\\Vec.h"
#include "..\\Utils\\Color.h"
#include "Sprite.h"
#include "SFX.h"
#include "Input.h"
#include <unordered_map>

extern void Init();
extern void Update(const float deltaTime);
extern void Render();
extern void Shutdown();

enum class TextStyle {
	Regular = sf::Text::Style::Regular,
	Bold = sf::Text::Style::Bold,
	Italic = sf::Text::Style::Italic,
	Strike_Through = sf::Text::Style::StrikeThrough,
	Underlined = sf::Text::Style::Underlined
};


class App
{
public:
	App(App& other) = delete;
	void operator = (const App& other) = delete; 

	static App& GetApp() {
		static App instance = App();
		return instance;
	}

	//setup window
	void SetupWindow(sf::Vector2u size, const std::string& windowTitle);

	// close window
	void CloseWindow();

	//functions to get the window size
	float GetWindowWidth() {return static_cast<float>(m_window.getSize().x);}
	float GetWindowHeight() {return static_cast<float>(m_window.getSize().y);}

	//function to get whether or not the window is currently focused
	bool GetFocused() const { return m_focused; }
	
	void RenderCircle(const Vec2& pos, const float r, const Color& color = Color::White(), const float outlineSize = 0.0f, const Color& outlineColor = Color::Transparent());
	void RenderQuad(const Vec2& pos, const Vec2& size, const float angle = 0.0f, const Color& color = Color::White(), const float outlineSize = 0.0f, const Color& outlineColor = Color::Transparent());
	void RenderLine(const Vec2& pos1, const Vec2& pos2, const Color& color = Color::White());
	void RenderSprite(const Sprite& sprite);
	void RenderText(const std::string& text, const Vec2& position, uint32_t size, const Color& color = Color::White(),
		const float outlineSize = 0.0f, const Color& outlineColor = Color::Transparent(), const std::string& font = "Arial");

	void AddTexture(const std::string& filePath);
	Vec2 GetTextureSize(const std::string& filePath);
	
	void AddFont(const std::string& name, const std::string& filePath);

	void ResetTextSettings();
	void setLetterSpacing(const float spacigns);
	void setLineSpacing(const float spacings);
	void setTextStyle(const TextStyle style);

	sf::SoundBuffer& GetSoundBuffer(const std::string& dsoundEffect);

	
private:
	App();
	~App() = default;

	//run the app
	void Run();
private:
	bool m_windowSet = false;
	bool m_focused = true;
	sf::RenderWindow m_window;
	sf::Clock m_clock;

	sf::CircleShape m_circle;
	sf::RectangleShape m_quad;
	std::array<sf::Vertex, 2> m_line;

	sf::Texture emptyTexture;
	sf::Sprite m_sprite;
	std::unordered_map<std::string, sf::Texture> m_textureMap;

	sf::Font emptyFont;
	sf::Text m_text;
	std::unordered_map<std::string, sf::Font> m_fontMap;

	std::unordered_map<std::string, sf::SoundBuffer> m_soundMap;

	friend int main();
	friend class Input;
};