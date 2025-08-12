#include "WindowManager.h"

#include <iostream>
#include <imgui_impl_win32.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

using namespace std;

WindowManager::WindowManager(void)
	: _hWnd(nullptr)
	, _width(0)
	, _height(0)
	, _resizeCallback()
{
}

WindowManager::~WindowManager(void)
{
	DestroyWindow(_hWnd);
}

bool WindowManager::Initialize(HINSTANCE hInstance, const wstring& title, int width, int height)
{
	_width = width;
	_height = height;

	WNDCLASSEXW wc{};
	wc.cbSize = sizeof(WNDCLASSEXW);
	wc.style = CS_CLASSDC;
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = title.c_str();
	
	if (RegisterClassExW(&wc) == false)
	{
		cout << "RegisterClassExW failed.\n";
		MessageBoxW(nullptr, L"RegisterClassExW failed.", L"Error",  MB_ICONERROR);
		return false;
	}

	RECT rect{0, 0, _width, _height};
	AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

	_hWnd = CreateWindowExW(0, wc.lpszClassName, title.c_str(), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr, hInstance, nullptr);
	if (_hWnd == nullptr)
	{
		cout << "CreateWindowExW failed.\n";
		MessageBoxW(nullptr, L"CreateWindowExW failed.", L"Error", MB_ICONERROR);
		return false;
	}
	SetWindowLongPtr(_hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

	ShowWindow(_hWnd, SW_SHOW);
	UpdateWindow(_hWnd);

	return true;
}

void WindowManager::SetResizeCallback(const std::function<void(int, int)>& callback)
{
	_resizeCallback = callback;
}

void WindowManager::OnResize(int width, int height)
{
	_width = width;
	_height = height;

	if(_resizeCallback)
	{
		_resizeCallback(width, height);
	}
}

LRESULT CALLBACK WindowManager::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
	{
		return true;
	}

	WindowManager* windowManager = reinterpret_cast<WindowManager*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

	switch (msg)
	{
	case WM_SIZE:
		if (windowManager)
		{
			windowManager->OnResize(LOWORD(lParam), HIWORD(lParam));
		}
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(hWnd, msg, wParam, lParam);
}
