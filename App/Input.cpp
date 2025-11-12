#include "Input.h"
#include "App.h"
#include "..\\Utils\\MathUtils.h"
#include <WinSock2.h>
#include <Xinput.h>

constexpr float THUMB_STICK_MAX_RANGE = 32768.0f;
constexpr float TRIGGER_MAX_RANGE = 255.0f;

std::map<KeyCode, bool> Input::KeyWasPressedMap;
std::map<KeyCode, bool> Input::KeyPressed;
std::map<KeyCode, bool> Input::KeyHandled;
std::map<MouseButton, bool> Input::MouseWasPressedMap;
std::map<MouseButton, bool> Input::MousePressed;
std::map<MouseButton, bool> Input::MouseHandled;
std::map<std::pair<int, GamepadButton>, bool> Input::GamepadWasPressedMap;
std::map<std::pair<int, GamepadButton>, bool> Input::GamepadPressed;
std::map<std::pair<int, GamepadButton>, bool> Input::GamepadHandled;

bool Input::requireFocus = false;

void Input::Reset()
{
	ResetKeys();
	ResetMouseButtons();
	ResetGamepadButtons();
}

bool Input::GetKey(KeyCode key)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	//check if the key inputted currently exists in the map
	if (KeyWasPressedMap.find(key) == KeyWasPressedMap.end())
	{
		//if it doesn't, add it to the map (doing this here means we only add keys to the map if the user actually wants to use them) 
		KeyWasPressedMap[key] = false;
		KeyHandled[key] = false;
		KeyPressed[key] = false;
	}
	//check if the key has been pressed
	if (sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(key)))
	{
		//if it has, set it's place in the map to true
		KeyWasPressedMap.at(key) = true;
		//return true as the key is being pressed
		return true;
	}
	//if it hasn't been pressed, return false
	return false;
}

bool Input::GetKeyDown(KeyCode key)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	//check first if the key exists in the map
	if (KeyWasPressedMap.find(key) == KeyWasPressedMap.end())
	{
		//if it doesn't, pass it onto the getKey so it can create a place in the map, and check if it is being pressed
		if (GetKey(key))
		{
			//if it sets the flag and return true that means the key has been pressed this frame
			KeyHandled.at(key) = true;
			KeyPressed.at(key) = true;
			return true;
		}
	}
	//if it does exist in the map, check if it was already handled this frame
	else if (KeyHandled.at(key)) {
		return true;
	}
	//if it does exist in the map and was not handled yet this frame, check if the value in the map is false and if the key is being pressed
	else if (GetKey(key) && !KeyPressed.at(key)) {
		//if it is, then this is the first frame where it's being pressed so set the flags and return true
		KeyHandled.at(key) = true;
		KeyPressed.at(key) = true;

		return true;
	}
	//if it's not being pressed make sure the flag reflects that
	else if (!GetKey(key)) {
		KeyPressed.at(key) = false;
	}

	//and return false as it's not being pressed
	return false;
}

bool Input::GetKeyUp(KeyCode key)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	//check if the key is currently down, if it isn't, and it was marked as being down, that means it's been release this frame
	if (!GetKey(key) && KeyWasPressedMap.at(key))
	{
		//return true to say it's been released
		return true;
	}
	//if not then the key is either still down, or was never put down in the first place, so just return false
	return false;
}

bool Input::GetMouseButton(MouseButton button)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	//check if the button inputted currently exists in the map
	if (MouseWasPressedMap.find(button) == MouseWasPressedMap.end())
	{
		//if it doesn't, add it to the map (doing this here means we only add buttons to the map if the user actually wants to use them) 
		MouseWasPressedMap[button] = false;
		MouseHandled[button] = false;
		MousePressed[button] = false;
	}
	//check if the button has been pressed
	if (sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(button)))
	{
		//if it has, set it's place in the map to true
		MouseWasPressedMap.at(button) = true;
		//return true as the button is being pressed
		return true;
	}
	//if it hasn't been pressed, return false
	return false;
}

bool Input::GetMouseButtonDown(MouseButton button)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	//check first if the button exists in the map
	if (MouseWasPressedMap.find(button) == MouseWasPressedMap.end())
	{
		//if it doesn't, pass it onto the getMouseButton so it can create a place in the map, and check if it is being pressed
		if (GetMouseButton(button))
		{
			//if it sets the flag and return true that means the key has been pressed this frame
			MouseHandled.at(button) = true;
			MousePressed.at(button) = true;
			return true;
		}
	}
	//if it does exist in the map, check if it was handled already this frame
	else if (MouseHandled.at(button)) {
		//if it was, then return true
		return true;
	}
	//if it does exist in the map and was not yet handled in this frame, check if the value in the map is false and if the button is being pressed
	else if (GetMouseButton(button) && !MousePressed.at(button)) {
		//if it is, then this is the first frame where it's being pressed so set the flags and return true
		MouseHandled.at(button) = true;
		MousePressed.at(button) = true;

		return true;
	}
	//if it's not being pressed make sure the flag reflects that
	else if (!GetMouseButton(button)) {
		MousePressed.at(button) = false;
	}

	//and return false as it's not being pressed
	return false;
}

bool Input::GetMouseButtonUp(MouseButton button)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	//check if the button is currently down, if it isn't, and it was marked as being down, that means it's been release this frame
	if (!GetMouseButton(button) && MouseWasPressedMap.at(button))
	{
		//return true to say it's been released
		return true;
	}
	//if not then the button is either still down, or was never put down in the first place, so just return false
	return false;
}

Vec2 Input::GetGlobalMousePosition()
{
	sf::Vector2i globalPos = sf::Mouse::getPosition();
	return Vec2(static_cast<float>(globalPos.x), static_cast<float>(globalPos.y));
}

Vec2 Input::GetMousePosition()
{
	App& app = App::GetApp();
	sf::Vector2i pos = sf::Mouse::getPosition(app.m_window);
	return Vec2(static_cast<float>(pos.x), static_cast<float>(pos.y));
}

bool Input::GetGamepadButton(int gamepad, GamepadButton button, bool adjusted)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	if (!adjusted) button = AdjustButton(gamepad, button);

	//check if the button inputted currently exists in the map
	if (GamepadWasPressedMap.find({ gamepad, button }) == GamepadWasPressedMap.end())
	{
		//if it doesn't, add it to the map (doing this here means we only add buttons to the map if the user actually wants to use them) 
		GamepadWasPressedMap[{gamepad, button}] = false;
		GamepadHandled[{gamepad, button}] = false;
		GamepadPressed[{gamepad, button}] = false;
	}
	//check if the button has been pressed
	//check first it isn't on the d-pad
	if (static_cast<int>(button) >= 0) {
		if (sf::Joystick::isButtonPressed(gamepad, static_cast<unsigned int>(button)))
		{
			//if it has, set it's place in the map to true
			GamepadWasPressedMap.at({ gamepad, button }) = true;
			//return true as the button is being pressed
				return true;
		}
	}
	//if it was on the d-pad
	else {
		bool registered = false;
		switch (button) {
		case GamepadButton::DpadSouth:
			if (sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::PovY) < -1) registered = true;
			break;
		case GamepadButton::DPadNorth:
			if (sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::PovY) > 1) registered = true;
			break;
		case GamepadButton::DPadEast:
			if (sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::PovX) > 1) registered = true;
			break;
		case GamepadButton::DPadWest:
			if (sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::PovX) < -1) registered = true;
			break;
		}

		if (registered) {
			//if it has, set it's place in the map to true
			GamepadWasPressedMap.at({ gamepad, button }) = true;
			//return true as the button is being pressed
			return true;
		}
	}

	//if it hasn't been pressed, return false
	return false;
}

bool Input::GetGamepadButtonDown(int gamepad, GamepadButton button)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	button = AdjustButton(gamepad, button);

	//check first if the button exists in the map
	if (GamepadWasPressedMap.find({ gamepad, button }) == GamepadWasPressedMap.end())
	{
		//if it doesn't, pass it onto the getMouseButton so it can create a place in the map, and check if it is being pressed
		if (GetGamepadButton(gamepad, button, true))
		{
			//if it sets the flag and return true that means the key has been pressed this frame
			GamepadHandled.at({ gamepad, button }) = true;
			GamepadPressed.at({ gamepad, button }) = true;
			return true;
		}
	}
	//if it does exist in the map, check if it was handled already this frame
	else if (GamepadHandled.at({ gamepad, button })) {
		//if it was, then return true
		return true;
	}
	//if it does exist in the map and was not yet handled in this frame, check if the value in the map is false and if the button is being pressed
	else if (GetGamepadButton(gamepad, button, true) && !GamepadPressed.at({ gamepad, button })) {
		//if it is, then this is the first frame where it's being pressed so set the flags and return true
		GamepadHandled.at({ gamepad, button }) = true;
		GamepadPressed.at({ gamepad, button }) = true;

		return true;
	}
	//if it's not being pressed make sure the flag reflects that
	else if (!GetGamepadButton(gamepad, button, true)) {
		GamepadPressed.at({gamepad, button }) = false;
	}

	//and return false as it's not being pressed
	return false;
}

bool Input::GetGamepadButtonUp(int gamepad, GamepadButton button)
{
	if (requireFocus && !App::GetApp().GetFocused()) return false;

	button = AdjustButton(gamepad, button);

	//check if the button is currently down, if it isn't, and it was marked as being down, that means it's been release this frame
	if (!GetGamepadButton(gamepad, button, true) && GamepadWasPressedMap.at({ gamepad, button }))
	{
		//return true to say it's been released
		return true;
	}
	//if not then the button is either still down, or was never put down in the first place, so just return false
	return false;
}

float Input::GetLStickX(int gamepad)
{
	if (requireFocus && !App::GetApp().GetFocused()) return 0.0f;

	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		value = (float)state.Gamepad.sThumbLX / THUMB_STICK_MAX_RANGE;
	}
	else {
		value = sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::X);
		value = Math::InverseLerp(-100.0f, 100.0f, value) * 2.0f - 1.0f;
	}

	return value;
}

float Input::GetLStickY(int gamepad)
{
	if (requireFocus && !App::GetApp().GetFocused()) return 0.0f;

	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		value = -(float)state.Gamepad.sThumbLY / THUMB_STICK_MAX_RANGE;
	}
	else {
		value = sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::Y);
		value = Math::InverseLerp(-100.0f, 100.0f, value) * 2.0f - 1.0f;
	}

	return value;
}

Vec2 Input::GetLStick(int gamepad)
{
	return Vec2(GetLStickX(gamepad), GetLStickY(gamepad));
}

float Input::GetLTrigger(int gamepad)
{
	if (requireFocus && !App::GetApp().GetFocused()) return 0.0f;

	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		value = (float)state.Gamepad.bLeftTrigger / TRIGGER_MAX_RANGE;
	}
	else {
		value = sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::U);
		value = Math::InverseLerp(-100.0f, 100.0f, value);
	}

	return value;
}

float Input::GetRTrigger(int gamepad)
{
	if (requireFocus && !App::GetApp().GetFocused()) return 0.0f;

	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		value = (float)state.Gamepad.bRightTrigger / TRIGGER_MAX_RANGE;
	}
	else {
		value = sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::V);
		value = Math::InverseLerp(-100.0f, 100.0f, value);
	}

	return value;
}

float Input::GetRStickX(int gamepad)
{
	if (requireFocus && !App::GetApp().GetFocused()) return 0.0f;

	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		value = (float)state.Gamepad.sThumbRX / THUMB_STICK_MAX_RANGE;
	}
	else {
		value = sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::Z);
		value = Math::InverseLerp(-100.0f, 100.0f, value) * 2.0f - 1.0f;
	}

	return value;
}

float Input::GetRStickY(int gamepad)
{
	if (requireFocus && !App::GetApp().GetFocused()) return 0.0f;

	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		value = -(float)state.Gamepad.sThumbRY / THUMB_STICK_MAX_RANGE;
	}
	else {
		value = sf::Joystick::getAxisPosition(gamepad, sf::Joystick::Axis::R);
		value = Math::InverseLerp(-100.0f, 100.0f, value) * 2.0f - 1.0f;
	}

	return value;
}

Vec2 Input::GetRStick(int gamepad)
{
	return Vec2(GetRStickX(gamepad), GetRStickY(gamepad));
}

void Input::ResetKeys()
{
	//reset each key
	for (auto& it : KeyWasPressedMap) {
		//if it's not currently being pressed, we need to reset the was pressed flag
		if (!sf::Keyboard::isKeyPressed(static_cast<sf::Keyboard::Key>(it.first)))
			it.second = false;
	}
	for (auto& it : KeyHandled) {
		it.second = false;
	}
}

void Input::ResetMouseButtons()
{
	//reset each mouse button
	for (auto& it : MouseWasPressedMap) {
		//if it's not currently being pressed, we need to reset the was pressed flag
		if (!sf::Mouse::isButtonPressed(static_cast<sf::Mouse::Button>(it.first)))
			it.second = false;
	}
	for (auto& it : MouseHandled) {
		it.second = false;
	}
}

void Input::ResetGamepadButtons()
{
	//reset each gamepad button
	for (auto& it : GamepadWasPressedMap) {
		//if it's not currently being pressed, we need to reset the was pressed flag
		if (static_cast<int>(it.first.second) > 0) {
			GamepadButton button = AdjustButton(it.first.first,it.first.second);
			if (!sf::Joystick::isButtonPressed(it.first.first, static_cast<unsigned int>(button)))
			{
				it.second = false;
			}
		}
		//if it was on the d-pad
		else {
			bool registered = false;
			switch (it.first.second) {
			case GamepadButton::DpadSouth:
				if (sf::Joystick::getAxisPosition(it.first.first, sf::Joystick::Axis::PovY) < -1) registered = true;
				break;
			case GamepadButton::DPadNorth:
				if (sf::Joystick::getAxisPosition(it.first.first, sf::Joystick::Axis::PovY) > 1) registered = true;
				break;
			case GamepadButton::DPadEast:
				if (sf::Joystick::getAxisPosition(it.first.first, sf::Joystick::Axis::PovX) > 1) registered = true;
				break;
			case GamepadButton::DPadWest:
				if (sf::Joystick::getAxisPosition(it.first.first, sf::Joystick::Axis::PovX) < -1) registered = true;
				break;
			}

			if (!registered) {
				it.second = false;
			}
		}
	}
	for (auto& it : GamepadHandled) {
		it.second = false;
	}
}

bool Input::IsXInput(int gamepad)
{
	XINPUT_STATE state;
	DWORD result = XInputGetState(gamepad, &state);

	float value = 0.0f;

	if (result == ERROR_SUCCESS) {
		return true;
	}
	else {
		return false;
	}
}

GamepadButton Input::AdjustButton(int gamepad, GamepadButton button)
{
	GamepadButton checkButton = button;
	if (!IsXInput(gamepad)) {
		switch (button) {
		case GamepadButton::Back:
			checkButton = GamepadButton::DualShockBack;
			break;
		case GamepadButton::Start:
			checkButton = GamepadButton::DualShockStart;
			break;
		case GamepadButton::L3:
			checkButton = GamepadButton::DualShockL3;
			break;
		case GamepadButton::R3:
			checkButton = GamepadButton::DualShockR3;
			break;
		case GamepadButton::South:
			checkButton = GamepadButton::East;
			break;
		case GamepadButton::East:
			checkButton = GamepadButton::West;
			break;
		case GamepadButton::West:
			checkButton = GamepadButton::South;
			break;
		}


	}

	return checkButton;
}
