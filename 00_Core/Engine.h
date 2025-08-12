#pragma once

#include <Windows.h>
#include <memory>
#include <string>

class WindowManager;
class RenderManager;
class InputManager;
class TimeManager;
class ImGuiManager;

class Engine abstract
{
public:
	virtual ~Engine() = default;

public:
	virtual bool Initialize(HINSTANCE hInstance, const std::wstring& title, int width, int height);
	int Run(void);

protected:
	virtual void Update(void) = 0;
	virtual void Render(void) = 0;

protected:
	std::unique_ptr<WindowManager> _windowManager;
	std::unique_ptr<RenderManager> _renderManager;
	std::unique_ptr<InputManager> _inputManager;
	std::unique_ptr<TimeManager> _timeManager;
	std::unique_ptr<ImGuiManager> _imguiManager;
};