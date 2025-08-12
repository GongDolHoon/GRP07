#pragma once

#include <Windows.h>
#include <array>

enum class KeyType
{
	Escape = VK_ESCAPE,
	W = 'W',
	A = 'A',
	S = 'S',
	D = 'D',
	
	LeftMouse = VK_LBUTTON,
	RightMouse = VK_RBUTTON
};

enum class KeyState
{
	None,
	Press,
	Down,
	Up,
	End,
};

enum
{
	KEY_TYPE_COUNT = static_cast<int>(UINT8_MAX) + 1,
	KEY_STATE_COUNT = static_cast<int>(KeyState::End)
};

class InputManager
{
public:
	InputManager(void);
	~InputManager(void) = default;

	InputManager(const InputManager&) = delete;
	InputManager(InputManager&&) = delete;
	InputManager& operator=(const InputManager&) = delete;
	InputManager& operator=(InputManager&&) = delete;

public:
	void Update(void);

public:
	inline bool IsKeyDown(KeyType key) const { return GetState(key) == KeyState::Down; }
	inline bool IsKeyPressed(KeyType key) const { return GetState(key) == KeyState::Press; }
	inline bool IsKeyUp(KeyType key) const { return GetState(key) == KeyState::Up; }

public:
	inline float GetMouseDeltaX(void) const { return static_cast<float>(_mouseDelta.x); }
	inline float GetMouseDeltaY(void) const { return static_cast<float>(_mouseDelta.y); }

private:
	inline KeyState GetState(KeyType key) const { return _keyStates[static_cast<uint8_t>(key)]; }

private:
	std::array<KeyState, KEY_TYPE_COUNT> _keyStates;
	POINT _mousePosition;
	POINT _previousMousePosition;
	POINT _mouseDelta;
};