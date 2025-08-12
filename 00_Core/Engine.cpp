#include "Engine.h"

#include <iostream>

#include "..\01_Manager\RenderManager.h"
#include "..\01_Manager\WindowManager.h"
#include "..\01_Manager\InputManager.h"
#include "..\01_Manager\TimeManager.h"
#include "..\01_Manager\ImGuiManager.h"

bool Engine::Initialize(HINSTANCE hInstance, const std::wstring& title, int width, int height)
{
	_windowManager = std::make_unique<WindowManager>();
	if (_windowManager->Initialize(hInstance, title, width, height) == false)
	{
		std::cout << "Window initializing failed.\n";
		MessageBoxW(nullptr, L"Window initializing failed.", L"Error", MB_OK);
		return false;
	}

	_renderManager = std::make_unique<RenderManager>();
	if (_renderManager->Initialize(_windowManager->GetHandle()) == false)
	{
		std::cout << "Renderer initilizing failed.\n";
		MessageBoxW(nullptr, L"Renderer initilizing failed.", L"Error", MB_OK);
		return false;
	}

	_imguiManager = std::make_unique<ImGuiManager>();
	_imguiManager->Initialize(_windowManager->GetHandle(), _renderManager->GetDevice(), _renderManager->GetContext());

	_inputManager = std::make_unique<InputManager>();
	_timeManager = std::make_unique<TimeManager>();
	_renderManager->SetTimeManager(_timeManager.get());

	return true;
}

int Engine::Run()
{
	MSG msg = {};

	while (msg.message != WM_QUIT)
	{
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			_inputManager->Update();
			_timeManager->Update();

			_imguiManager->BeginFrame();

			if (_inputManager->IsKeyDown(KeyType::Escape))
			{
				PostQuitMessage(0);
				continue;
			}

			Update();
			Render();
		}
	}

	return static_cast<int>(msg.wParam);
}
