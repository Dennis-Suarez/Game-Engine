#pragma once

#include "SFML/Graphics.hpp"
#include <map>
#include "..\\Utils\Vec.h"


enum class KeyCode {
	Key_Unknown = sf::Keyboard::Key::Unknown,
	Space = sf::Keyboard::Key::Space,
	Apostrophe = sf::Keyboard::Key::Apostrophe,
	Comma = sf::Keyboard::Key::Comma,
	Subtract = sf::Keyboard::Key::Subtract,
	Add = sf::Keyboard::Key::Add,
	Mutiply = sf::Keyboard::Key::Multiply,
	Divide = sf::Keyboard::Key::Divide,
	Period = sf::Keyboard::Key::Period,
	Dot = sf::Keyboard::Key::Period,
	ForwardSlash = sf::Keyboard::Key::Slash,
	BackSlash = sf::Keyboard::Key::Backslash,
	Zero = sf::Keyboard::Key::Num0,
	One = sf::Keyboard::Key::Num1,
	Two = sf::Keyboard::Key::Num2,
	Three = sf::Keyboard::Key::Num3,
	Four = sf::Keyboard::Key::Num4,
	Five = sf::Keyboard::Key::Num5,
	Six = sf::Keyboard::Key::Num6,
	Seven = sf::Keyboard::Key::Num7,
	Eight = sf::Keyboard::Key::Num8,
	Nine = sf::Keyboard::Key::Num9,
	Semicolon = sf::Keyboard::Key::Semicolon,
	Equals = sf::Keyboard::Key::Equal,
	A = sf::Keyboard::Key::A,
	B = sf::Keyboard::Key::B,
	C = sf::Keyboard::Key::C,
	D = sf::Keyboard::Key::D,
	E = sf::Keyboard::Key::E,
	F = sf::Keyboard::Key::F,
	G = sf::Keyboard::Key::G,
	H = sf::Keyboard::Key::H,
	I = sf::Keyboard::Key::I,
	J = sf::Keyboard::Key::J,
	K = sf::Keyboard::Key::K,
	L = sf::Keyboard::Key::L,
	M = sf::Keyboard::Key::M,
	N = sf::Keyboard::Key::N,
	O = sf::Keyboard::Key::O,
	P = sf::Keyboard::Key::P,
	Q = sf::Keyboard::Key::Q,
	R = sf::Keyboard::Key::R,
	S = sf::Keyboard::Key::S,
	T = sf::Keyboard::Key::T,
	U = sf::Keyboard::Key::U,
	V = sf::Keyboard::Key::V,
	W = sf::Keyboard::Key::W,
	X = sf::Keyboard::Key::X,
	Y = sf::Keyboard::Key::Y,
	Z = sf::Keyboard::Key::Z,
	LeftSqaureBracket = sf::Keyboard::Key::LBracket,
	RightSquareBracket = sf::Keyboard::Key::RBracket,
	Esc = sf::Keyboard::Key::Escape,
	Enter = sf::Keyboard::Key::Enter,
	Tab = sf::Keyboard::Key::Tab,
	Backspace = sf::Keyboard::Key::Backspace,
	Insert = sf::Keyboard::Key::Insert,
	Delete = sf::Keyboard::Key::Delete,
	RightArrow = sf::Keyboard::Key::Right,
	LeftArrow = sf::Keyboard::Key::Left,
	UpArrow = sf::Keyboard::Key::Up,
	DownArrow = sf::Keyboard::Key::Down,
	PageUp = sf::Keyboard::Key::PageUp,
	PageDown = sf::Keyboard::Key::PageDown,
	Home = sf::Keyboard::Key::Home,
	End = sf::Keyboard::Key::End,
	Pause = sf::Keyboard::Key::Pause,
	F1 = sf::Keyboard::Key::F1,
	F2 = sf::Keyboard::Key::F2,
	F3 = sf::Keyboard::Key::F3,
	F4 = sf::Keyboard::Key::F4,
	F5 = sf::Keyboard::Key::F5,
	F6 = sf::Keyboard::Key::F6,
	F7 = sf::Keyboard::Key::F7,
	F8 = sf::Keyboard::Key::F8,
	F9 = sf::Keyboard::Key::F9,
	F10 = sf::Keyboard::Key::F10,
	F11 = sf::Keyboard::Key::F11,
	F12 = sf::Keyboard::Key::F12,
	F13 = sf::Keyboard::Key::F13,
	F14 = sf::Keyboard::Key::F14,
	F15 = sf::Keyboard::Key::F15,
	KeyPadZero = sf::Keyboard::Key::Numpad0,
	KeypadOne = sf::Keyboard::Key::Numpad1,
	KeyPadTwo = sf::Keyboard::Key::Numpad2,
	KeyPadThree = sf::Keyboard::Key::Numpad3,
	KeyPadFour = sf::Keyboard::Key::Numpad4,
	KeyPadFive = sf::Keyboard::Key::Numpad5,
	KeyPadSix = sf::Keyboard::Key::Numpad6,
	KeyPadSeven = sf::Keyboard::Key::Numpad7,
	KeyPadEight = sf::Keyboard::Key::Numpad8,
	KeyPadNine = sf::Keyboard::Key::Numpad9,
	LeftShift = sf::Keyboard::Key::LShift,
	RightShift = sf::Keyboard::Key::RShift,
	LeftControl = sf::Keyboard::Key::LControl,
	RightControl = sf::Keyboard::Key::RControl,
	LeftAlt = sf::Keyboard::Key::LAlt,
	RightAlt = sf::Keyboard::Key::RAlt,
	LeftSuper = sf::Keyboard::Key::LSystem,
	RightSuper = sf::Keyboard::Key::RSystem,
	Menu = sf::Keyboard::Key::Menu
};

enum class MouseButton {
	Left = sf::Mouse::Button::Left,
	Right = sf::Mouse::Button::Right,
	Middle = sf::Mouse::Button::Middle,
	Extra1 = sf::Mouse::Button::Extra1,
	Extra2 = sf::Mouse::Button::Extra2,
};

enum class GamepadButton {
	South = 0,
	East = 1,
	West = 2,
	North = 3,
	LBumper = 4,
	RBumper = 5,
	Back = 6,
	Start = 7,
	L3 = 8,
	R3 = 9,
	DpadSouth = -1,
	DPadEast = -2,
	DPadWest = -3,
	DPadNorth = -4,

	DualShockBack = 8,
	DualShockStart = 9,
	DualShockL3 = 10,
	DualShockR3 = 11
};

class Input {
public:
	//resets the input each frame
	static void Reset();

	//checks if a key is being pressed this frame
	static bool GetKey(KeyCode key);

	//checks if a key button has been pressed for it's first frame this frame
	static bool GetKeyDown(KeyCode key);

	//checks if a key button has been released this frame
	static bool GetKeyUp(KeyCode key);

	//checks if a mouse button is being pressed this frame
	static bool GetMouseButton(MouseButton button);

	//checks if a mouse button has been pressed for it's first frame this frame
	static bool GetMouseButtonDown(MouseButton button);

	//checks if a mouse button has been released this frame
	static bool GetMouseButtonUp(MouseButton button);

	//gets the position of the mouse relative to the desktop
	static Vec2 GetGlobalMousePosition();

	//gets the position of the mouse relative to the window
	static Vec2 GetMousePosition();

	//checks if a gamepad button is being pressed this frame
	static bool GetGamepadButton(int gamepad, GamepadButton button, bool adjusted = false);

	//checks if a gamepad button has been pressed for it's first frame this frame
	static bool GetGamepadButtonDown(int gamepad, GamepadButton button);

	//checks if a gamepad button has been released this frame
	static bool GetGamepadButtonUp(int gamepad, GamepadButton button);

	//get the normalized x-value of the left stick
	static float GetLStickX(int gamepad);
	//get the normalized y-value of the left stick
	static float GetLStickY(int gamepad);

	//get the left stick
	static Vec2 GetLStick(int gamepad);

	//get the normalized y-value of the right stick
	static float GetRStickX(int gamepad);
	//get the normalized y-value of the right stick
	static float GetRStickY(int gamepad);

	//get the right stick
	static Vec2 GetRStick(int gamepad);

	//get the normalized trigger values
	static float GetLTrigger(int gamepad);
	static float GetRTrigger(int gamepad);

	static void SetRequireFocus(bool required) { requireFocus = required; }
	static bool GetRequireFocus() { return requireFocus; }

private:
	//reset keys
	static void ResetKeys();
	static void ResetMouseButtons();
	static void ResetGamepadButtons();
	static bool IsXInput(int gamepad);
	static GamepadButton AdjustButton(int gamepad, GamepadButton button);
private:
	//map of the booleans for if a key has been pressed
	static std::map<KeyCode, bool> KeyWasPressedMap;
	//map of boolean for if a key is being pressed
	static std::map<KeyCode, bool> KeyPressed;
	//map of booleans for if a key has been processed
	static std::map<KeyCode, bool> KeyHandled;

	//map of booleans for if a mouse button has been pressed
	static std::map<MouseButton, bool> MouseWasPressedMap;
	//map of boolean for if a mouse button is being pressed
	static std::map<MouseButton, bool> MousePressed;
	//map of boolean for if a mouse button has been processed
	static std::map<MouseButton, bool> MouseHandled;

	//map of booleans for if a gamepad button has been pressed
	static std::map<std::pair<int, GamepadButton>, bool> GamepadWasPressedMap;
	//map of boolean for if a gamepad button is being pressed
	static std::map<std::pair<int, GamepadButton>, bool> GamepadPressed;
	//map of boolean for if a gamepad button has been processed
	static std::map<std::pair<int, GamepadButton>, bool> GamepadHandled;

	static bool requireFocus;
};
