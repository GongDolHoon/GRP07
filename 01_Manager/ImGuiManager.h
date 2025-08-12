#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <memory>
#include <vector>
#include <string>
#include <utility>

class Camera;
class GameObject;
class MeshRenderer;

class ImGuiManager
{
public:
	ImGuiManager(void);
	~ImGuiManager(void) = default;

public:
	bool Initialize(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context);
	void BeginFrame();
	void Render(size_t fps, Camera* camera, const std::vector<std::pair<std::string, GameObject*>>& buttonObjects, const std::vector<std::pair<std::string, MeshRenderer*>>& orbitRenderers, float& timeScale);
	void EndFrame();
	void Shutdown();

public:
	inline float GetPanelWidth(void) const { return _panelWidth; }

private:
	float _panelWidth;
};