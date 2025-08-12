#include "InputManager.h"

InputManager::InputManager(void)
{
	_keyStates.fill(KeyState::None);
	_mousePosition = {0, 0};
	_previousMousePosition = {0, 0};
	_mouseDelta = {0, 0};
	GetCursorPos(&_previousMousePosition);
}

void InputManager::Update(void)
{
	BYTE asciiKeys[KEY_TYPE_COUNT] = {};
	if (GetKeyboardState(asciiKeys) == false)
	{
		return;
	}

	for (size_t key = 0; key < KEY_TYPE_COUNT; ++key)
	{
		KeyState& state = _keyStates[key];

		if (asciiKeys[key] & 0x80)
		{
			if (state == KeyState::Press || state == KeyState::Down)
			{
				state = KeyState::Press;
			}
			else
			{
				state = KeyState::Down;
			}
		}
		else
		{
			if (state == KeyState::Press || state == KeyState::Down)
			{
				state = KeyState::Up;
			}
			else
			{
				state = KeyState::None;
			}
		}
	}

	_previousMousePosition = _mousePosition;
	GetCursorPos(&_mousePosition);
	_mouseDelta.x = _mousePosition.x - _previousMousePosition.x;
	_mouseDelta.y = _mousePosition.y - _previousMousePosition.y;
}