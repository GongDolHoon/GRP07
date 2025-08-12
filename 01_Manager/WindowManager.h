#pragma once

#include <Windows.h>
#include <string>
#include <functional>

class WindowManager
{
public:
	WindowManager(void);
	~WindowManager(void);

	WindowManager(const WindowManager&) = delete;
	WindowManager(WindowManager&&) = delete;
	WindowManager& operator=(const WindowManager&) = delete;
	WindowManager& operator=(WindowManager&&) = delete;

public:
	bool Initialize(HINSTANCE hInstance, const std::wstring& title, int width, int height);
	void SetResizeCallback(const std::function<void(int, int)>& callback);
	void OnResize(int width, int height);

public:
	inline HWND GetHandle(void) const { return _hWnd; }
	inline int GetWidth(void) const { return _width; }
	inline int GetHeight(void) const { return _height; }

private:
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
	std::function<void(int, int)> _resizeCallback;

private:
	HWND _hWnd;
	int _width;
	int _height;
};